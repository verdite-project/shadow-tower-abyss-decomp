typedef struct {
    char pad[0x40];
    float x, y;
    int x48, x4C;
    char pad2[0x20];
    float v[4];
} Cam;

extern Cam *gs_text_style_00201E60;

void GsText_SetColorIdx(int v) {
    gs_text_style_00201E60->x4C = v;
    gs_text_style_00201E60->x48 = v;
}
