typedef unsigned int u32;

/* Append four words to a packet. */
u32 *Vec4i_Set(void *p_in, u32 a, u32 b, u32 c, u32 d) {
    u32 *p = (u32 *)p_in;

    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}
