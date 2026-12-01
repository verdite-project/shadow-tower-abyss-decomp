#include "game/data.h"
#include "game/core.h"

typedef struct {
    s8 a, b;
} P;

typedef struct {
    P p[4];
} Q;

extern Rec8a play_time_sbss_00202388;
extern Rec8a play_time_sbss_00202398;
extern Rec8a play_time_sbss_00202380;
extern Rec8a play_time_sbss_002023A0;

s32 PlayTime_DiffNow(void);
s32 mktime(struct tm *);
void sceCdReadClock(void *);

Rec8a play_time_sbss_00202388;
Rec8a play_time_sbss_00202380;

s32 PlayTime_Update(void) {
    s32 r;
    Rec8a t;

    r = PlayTime_DiffNow();
    t = play_time_sbss_00202388;
    r += t.second + (t.minute + (t.hour + t.day * 99) * 60) * 60;
    play_time_sbss_00202398.second = r % 60;
    play_time_sbss_00202398.minute = (r / 60) % 60;
    play_time_sbss_00202398.hour = (r / 3600) % 99;
    play_time_sbss_00202398.day = r / 356400;
    return 1;
}

struct tm {
    s32 tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
};

static inline s32 yday(Rec8a c) {
    struct tm t;

    t.tm_sec = c.second;
    t.tm_min = c.minute;
    t.tm_hour = c.hour;
    t.tm_mday = c.day - 1;
    t.tm_mon = c.month - 1;
    t.tm_year = c.year + 100;
    mktime(&t);
    return t.tm_yday;
}

s32 PlayTime_Diff(Rec8a a, Rec8a b) {
    s32 d1 = yday(a);
    s32 d2 = yday(b);

    if (a.year != b.year) {
        s32 k;

        if (a.year % 4) {
            k = (b.year - a.year) * 365;
        } else {
            k = (b.year - a.year) * 366;
        }
        d2 += k;
    }
    return (b.second - a.second) +
           ((b.minute - a.minute) + ((b.hour - a.hour) + (d2 - d1) * 24) * 60) * 60;
}

s32 PlayTime_DiffNow(void) {
    return PlayTime_Diff(*(Rec8a *)&(*(Rec8 *)&play_time_sbss_00202380),
            *(Rec8a *)&(*(Rec8 *)&play_time_sbss_002023A0));
}

void PlayTime_CopyClock(u8 *p_in) {
    Q *p = (Q *)p_in;

    *p = (*(Q *)&play_time_sbss_00202398);
}

/* Commit a pending pair of 64-bit values. */

void PlayTime_Resume(void) {
    if (play_time_sbss_00202390) {
        (*(long long *)&play_time_sbss_00202388) = (*(long long *)&play_time_sbss_00202398);
        (*(long long *)&(*(Rec8 *)&play_time_sbss_00202380)) =
                (*(long long *)&(*(Rec8 *)&play_time_sbss_002023A0));
        play_time_sbss_00202390 = 0;
    }
}

void PlayTime_Pause(void) {
    play_time_sbss_00202390 = 1;
}

#define BCD(x) (((x) & 0xF) + ((x) >> 4) * 10)

s32 PlayTime_Tick(void) {
    if (play_time_sbss_00202390 != 0) {
        return 0;
    }
    sceCdReadClock(&play_time_sbss_002023A0);
    play_time_sbss_002023A0.second = BCD(play_time_sbss_002023A0.second);
    play_time_sbss_002023A0.minute = BCD(play_time_sbss_002023A0.minute);
    play_time_sbss_002023A0.hour = BCD(play_time_sbss_002023A0.hour);
    play_time_sbss_002023A0.day = BCD(play_time_sbss_002023A0.day);
    play_time_sbss_002023A0.month = BCD(play_time_sbss_002023A0.month);
    play_time_sbss_002023A0.year = BCD(play_time_sbss_002023A0.year);
    PlayTime_Update();
    return 1;
}

#define BCD(x) (((x) & 0xF) + ((x) >> 4) * 10)

void PlayTime_Load(u8 *a_in) {
    Rec8a *a = (Rec8a *)a_in;

    play_time_sbss_00202390 = 0;
    play_time_sbss_00202388.second = a->second;
    play_time_sbss_00202388.minute = a->minute;
    play_time_sbss_00202388.hour = a->hour;
    play_time_sbss_00202388.day = a->day;
    play_time_sbss_00202388.month = a->month;
    play_time_sbss_00202388.year = a->year;
    sceCdReadClock(&play_time_sbss_00202380);
    play_time_sbss_00202380.second = BCD(play_time_sbss_00202380.second);
    play_time_sbss_00202380.minute = BCD(play_time_sbss_00202380.minute);
    play_time_sbss_00202380.hour = BCD(play_time_sbss_00202380.hour);
    play_time_sbss_00202380.day = BCD(play_time_sbss_00202380.day);
    play_time_sbss_00202380.month = BCD(play_time_sbss_00202380.month);
    play_time_sbss_00202380.year = BCD(play_time_sbss_00202380.year);
}

#define BCD(x) (((x) & 0xF) + ((x) >> 4) * 10)

void PlayTime_Reset(void) {
    play_time_sbss_00202390 = 0;
    play_time_sbss_00202388.second = 0;
    play_time_sbss_00202388.minute = 0;
    play_time_sbss_00202388.hour = 0;
    play_time_sbss_00202388.day = 0;
    play_time_sbss_00202388.month = 0;
    play_time_sbss_00202388.year = 0;
    sceCdReadClock(&play_time_sbss_00202380);
    play_time_sbss_00202380.second = BCD(play_time_sbss_00202380.second);
    play_time_sbss_00202380.minute = BCD(play_time_sbss_00202380.minute);
    play_time_sbss_00202380.hour = BCD(play_time_sbss_00202380.hour);
    play_time_sbss_00202380.day = BCD(play_time_sbss_00202380.day);
    play_time_sbss_00202380.month = BCD(play_time_sbss_00202380.month);
    play_time_sbss_00202380.year = BCD(play_time_sbss_00202380.year);
}
