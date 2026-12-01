typedef struct {
    char pad[0x40];
    float x, y;
    int x48, x4C;
    char pad2[0x20];
    float v[4];
} Cam;

extern Cam *gs_text_style_00201E60;

void GsText_SetScaleVec(float *v) {
    gs_text_style_00201E60->x = v[0];
    gs_text_style_00201E60->y = v[1];
}
