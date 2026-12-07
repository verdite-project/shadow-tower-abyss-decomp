#include "game/core.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/sifdev.h"

FileHandle file_handles[16];
ArcDir arc_dir;
s32 host_read_busy;
s32 arc_on_host;
s32 cd_initialized;
FileHandle *arc_file;

void Arc_LoadFileTo(s32 hash, void *dst, s32 size) {
    u8 *out = dst;
    FileHandle *file;
    u32 buf_size;
    u32 packed_size;
    u32 unpacked;
    u32 done;
    u8 *src;
    u32 len;
    u32 step;

    file = Arc_FindByHash(hash);
    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        buf_size = file->entry->buf_size;
        break;
    case FILE_HANDLE_ARCHIVE:
        buf_size = file->size;
        break;
    default:
        buf_size = 0;
        break;
    }

    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        packed_size = file->entry->packed_size;
        break;
    case FILE_HANDLE_ARCHIVE:
        packed_size = file->size;
        break;
    default:
        packed_size = 0;
        break;
    }

    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        unpacked = file->entry->size;
        break;
    case FILE_HANDLE_ARCHIVE:
        unpacked = file->size;
        break;
    default:
        unpacked = 0;
        break;
    }

    done = 0;
    src = out;
    if (file->compression != COMPRESSION_NONE) {
        src = out + ((buf_size - (packed_size + 1)) & ~0xF);
    }

    File_Read(file, src, packed_size, 1);
    Timer_GetTicks();
    for (; done < unpacked;) {
        switch (file->compression) {
        case COMPRESSION_NONE:
            len = 0x4000;
            step = len;
            break;
        case COMPRESSION_LZ_B:
            len = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (unpacked - done < len) {
                len = unpacked - done;
            }

            Lz_DecompressB(out, src, step, len);
            break;
        case COMPRESSION_LZ:
            len = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (unpacked - done < len) {
                len = unpacked - done;
            }

            Lz_Decompress(out, src, step, len);
            break;
        default:
            len = 0;
            step = 0;
            break;
        }

        done += len;
        src += step;
        out += len;
    }

    if (file->fd >= 0) {
        sceClose(file->fd);
        file->fd = -1;
    }

    file->size = 0;
    file->start = 0;
}

void File_GetEntry(FileHandle *f, ArcEntry **out) {
    *out = f->entry;
}

s32 File_GetBufSize(FileHandle *f) {
    switch (f->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        return f->entry->buf_size;
    case FILE_HANDLE_ARCHIVE:
        return f->size;
    default:
        return 0;
    }
}

s32 File_GetSize(FileHandle *f) {
    switch (f->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        return f->entry->size;
    case FILE_HANDLE_ARCHIVE:
        return f->size;
    default:
        return 0;
    }
}

s32 File_WaitRead(FileHandle *f, s32 wait) {
    s32 status = 1;

    if (arc_on_host) {
        if (!(f->flags & FILE_HANDLE_ARCHIVE)) {
            f = arc_file;
        }

        if (wait == 0) {
            sceIoctl(f->fd, 1, &status);
            if (f == arc_file && status == 0) {
                host_read_busy = 0;
            }
        } else {
            do {
                sceIoctl(f->fd, 1, &status);
                sceGsSyncV(0);
            } while (status);

            if (f == arc_file) {
                host_read_busy = 0;
            }
        }
    } else {
        status = sceCdSync(wait != 1);
    }

    return status;
}

static inline void File_SeekInline(FileHandle *f) {
    switch (*(u16 *)&f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case FILE_HANDLE_ENTRY:
        sceLseek(arc_file->fd, f->pos, 0);
        break;
    case FILE_HANDLE_ARCHIVE:
        sceLseek(f->fd, f->pos, 0);
        break;
    }
}

static inline void File_SeekInlineB(FileHandle *f) {
    switch (f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case FILE_HANDLE_ENTRY:
        sceLseek(arc_file->fd, f->pos, 0);
        break;
    case FILE_HANDLE_ARCHIVE:
        sceLseek(f->fd, f->pos, 0);
        break;
    }
}

s32 File_Read(FileHandle *f, void *buf_in, u32 n_in, s32 mode) {
    u8 *buf = buf_in;
    s32 n = n_in;
    u8 sector[2048];
    u8 sector2[2048];
    u8 cd_mode[4];
    s32 left;
    s32 len;
    s32 err;
    s32 sectors;
    s32 off;

    left = f->size - (f->pos - f->start);
    len = n;
    if (left <= 0) {
        return 0;
    }

    if (left < n) {
        len = left;
    }

    if ((*(u16 *)&f->flags & FILE_HANDLE_ARCHIVE) && f->fd >= 0) {
        if (mode) {
            File_SeekInline(f);
            sceRead(f->fd, buf, n);
            File_WaitRead(f, mode);
            f->pos += n;
        } else {
            File_SeekInline(f);
            sceRead(f->fd, buf, (len + 0x7FF) & ~0x7FF);
            f->pos += len;
        }

        return left;
    }

    if (arc_on_host) {
        if (host_read_busy) {
            return left;
        }

        if (arc_file->fd >= 0) {
            if (mode) {
                File_SeekInlineB(f);
                sceRead(arc_file->fd, buf, n);
                File_WaitRead(f, mode);
                f->pos += n;
            } else {
                File_SeekInlineB(f);
                host_read_busy = 1;
                sceRead(arc_file->fd, buf, (len + 0x7FF) & ~0x7FF);
                f->pos += len;
            }
        }
    } else {
        memset(cd_mode, 0, 4);
        cd_mode[0] = 0;
        cd_mode[1] = 1;
        cd_mode[2] = 0;
        cd_mode[3] = 0;
        if (!mode) {
            goto nm;
        }

        {
            err = 0;
            off = f->pos & 0x7FF;
            if (off) {
                len = 0x800 - off;
                if (left < len) {
                    len = left;
                }

                if (n < len) {
                    len = n;
                }

                memset(cd_mode, 0, 4);
                cd_mode[0] = 0;
                cd_mode[1] = 1;
                cd_mode[2] = 0;
                cd_mode[3] = 0;
                do {
                    while (sceCdRead(f->pos >> 11, 1, sector, (sceCdRMode *)cd_mode) == 0) {
                    }

                    if (!File_WaitRead(f, mode)) {
                        err = sceCdGetError();
                    }
                } while (err != 0 && err != 1);

                memcpy(buf, sector + (f->pos & 0x7FF), len);
                f->pos += len;
                left -= len;
                buf += len;
                n -= len;
                if (left == 0) {
                    return 0;
                }

                if (n == 0) {
                    return left;
                }
            }

            len = (n / 0x800) << 11;
            if (left < len) {
                len = left;
            }

            if (n < len) {
                len = n;
            }

            if (len) {
                sectors = len / 0x800;
                do {
                    while (sceCdRead(f->pos >> 11, sectors, buf, (sceCdRMode *)cd_mode) == 0) {
                    }

                    if (!File_WaitRead(f, mode)) {
                        err = sceCdGetError();
                    }
                } while (err != 0 && err != 1);
            }

            f->pos += len;
            left -= len;
            buf += len;
            n -= len;
            if (left == 0) {
                return 0;
            }

            if (n == 0) {
                return left;
            }

            if (n) {
                memset(cd_mode, 0, 4);
                cd_mode[0] = 0;
                cd_mode[1] = 1;
                cd_mode[2] = 0;
                cd_mode[3] = 0;
                do {
                    while (sceCdRead(f->pos >> 11, 1, sector2, (sceCdRMode *)cd_mode) == 0) {
                    }

                    if (!File_WaitRead(f, mode)) {
                        err = sceCdGetError();
                    }
                } while (err != 0 && err != 1);

                memcpy(buf, sector2, n);
                f->pos += n;
                left -= n;
                if (left == 0) {
                    return 0;
                }

                return left;
            }

            left = 0;
            goto out;
        }
rd:
        if (sceCdRead(f->pos >> 11, n, buf, (sceCdRMode *)cd_mode) == 0) {
            goto rd;
        }

        f->pos += len;
    }

out:

    return left;
nm:
    n = ((len + 0x7FF) & ~0x7FF) / 0x800;
    goto rd;
}

void File_Close(FileHandle *f) {
    if (f->fd >= 0) {
        sceClose(f->fd);
        f->fd = -1;
    }

    f->size = 0;
    f->start = 0;
}

static inline FileHandle *File_FindFreeInline(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (file_handles[i].size == 0) {
            return &file_handles[i];
        }
    }

    return NULL;
}

FileHandle *Arc_FindByHash(s32 hash) {
    s32 count;
    ArcEntry *entry;
    s32 i;
    FileHandle *file;

    count = arc_dir.count;
    entry = NULL;
    if (arc_mode == 3 && arc_on_host == 0) {
        return NULL;
    }

    for (i = 0; i < count; i++) {
        entry = &arc_dir.entries[i];
        if (hash == entry->hash) {
            break;
        }
    }

    if (i == count) {
        return NULL;
    }

    file = File_FindFreeInline();
    file->start = arc_file->start + (entry->sector << 11);
    file->pos = file->start;
    file->hash = entry->hash;
    file->entry = entry;
    file->flags = arc_file->flags;
    file->flags &= 0x300;
    file->compression = (u8)entry->tag[3] - '0';
    file->fd = -1;
    file->size = entry->packed_size;

    return file;
}

void Arc_Mount(const char *arc_path, s32 mode, s32 entry_count) {
    char path[256];
    char name[256];
    s32 cd_file[12];
    s32 cd_mode;
    char *p;
    char c;
    FileHandle *f;

    /* PORTING: cd_mode 0 opens the archive with sceOpen at "host0:S:/STA/<name>" (the development
       host), any other mode finds it on the disc. A host takes the host0 branch with its own path,
       and must set arc_file->size to 0x800 there whatever arc_mode is: File_Read clamps every read
       to size. */
    cd_mode = mode & 0x300;
    arc_on_host = cd_mode == 0;
    arc_mode = mode & 3;
    Cd_Init(cd_mode, 0);
    arc_file = File_FindFreeInline();
    if (arc_on_host != 0) {
        strcpy(name, arc_path);
        c = name[0];
        p = name;
        if (c != 0) {
            do {
                if (c == 0x5C) {
                    *p = 0x2F;
                }

                p++;
                c = *p;
            } while (c != 0);
        }

        sprintf(path, "%s%s%s", "host0:", "S:/STA/", name + 1);
        arc_file->start = 0;
        arc_file->pos = 0;
        arc_file->hash = 0;
        arc_file->entry = NULL;
        arc_file->flags = FILE_HANDLE_ARCHIVE;
        arc_file->fd = sceOpen((u8 *)path, 0x8001, 0x124);
        if (arc_mode != 0) {
            arc_file->size = 0x800;
        }
    } else {
        strcpy(path, "");
        strcat(path, arc_path);
        strcat(path, ";1");
        memset(cd_file, 0, 0x24);
        sceCdSearchFile((sceCdlFILE *)cd_file, path);
        arc_file->start = cd_file[0] << 11;
        arc_file->pos = arc_file->start;
        arc_file->hash = 0;
        arc_file->entry = NULL;
        arc_file->flags = cd_mode | FILE_HANDLE_ARCHIVE;
        arc_file->fd = -1;
        arc_file->size = 0x800;
    }

    if (entry_count == 0) {
        File_Read(arc_file, &arc_dir, 0x800, 1);
        f = arc_file;
        switch (f->flags) {
        case 0x100:
        case 0x200:
            f->pos = f->start;
            break;
        case 0x101:
        case 0x201:
            f->pos = f->start;
            break;
        case 0:
            f->pos = f->start;
            sceLseek(arc_file->fd, f->pos, 0);
            break;
        case 1:
            f->pos = 0;
            sceLseek(f->fd, f->pos, 0);
            break;
        }

        entry_count = arc_dir.count;
        arc_file->size = (entry_count << 5) + 0x10;
    }

    File_Read(arc_file, &arc_dir, (entry_count << 5) + 0x10, 1);
    arc_file->size = arc_dir.size;
}

void Cd_Init(s32 mode, s32 force) {
    if ((cd_initialized == 0) || (force != 0)) {
        if (mode != 0) {
            do {
            } while (sceCdInit(0) == 0);

            if (mode == 0x100) {
                sceCdMmode(1);
            } else if (mode == 0x200) {
                sceCdMmode(2);
            }
        }

        if (cd_initialized == 0) {
            memset(file_handles, 0, sizeof(file_handles));
            memset(&arc_dir, 0, sizeof(arc_dir));
            cd_initialized = 1;
        }
    }
}

s32 arc_mode = 3;
