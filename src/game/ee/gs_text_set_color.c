typedef struct {
    char pad[0x40];
    float x, y;
    int x48, x4C;
    char pad2[0x20];
    float v[4];
} Cam;

extern Cam *gs_text_style_00201E60;

void GsText_SetColor(float a, float b, float c, float d) {
    gs_text_style_00201E60->v[0] = a;
    gs_text_style_00201E60->v[1] = c;
    gs_text_style_00201E60->v[2] = b;
    gs_text_style_00201E60->v[3] = d;
}
