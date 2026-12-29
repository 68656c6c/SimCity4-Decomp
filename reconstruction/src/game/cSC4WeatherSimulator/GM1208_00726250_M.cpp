//@@block 00726250
extern float DAT_00ab3518;
struct Row_6250 { unsigned char* b; unsigned char* e; unsigned char* c; };
struct Wx_6250 {
    int p0[11]; int w; int h; int p34[2]; float sx; float sy; int p44[41]; Row_6250* rows;
    void SetManualMoistureAddition(float x0, float y0, float x1, float y1, float v);
};
#pragma code_seg(".text$00726250")
void Wx_6250::SetManualMoistureAddition(float x0, float y0, float x1, float y1, float v)
{
    float cv = v;
    if (v < 0.0f) cv = 0.0f;
    else if (v > 255.0f) cv = 255.0f;
    union { float f; int i; } u;
    u.f = cv * 1.275f + DAT_00ab3518;
    int i0 = (int)(x0 * sx);
    int j0 = (int)(y0 * sy);
    int i1 = (int)(x1 * sx);
    int j1 = (int)(y1 * sy);
    if (i0 < 0) i0 = 0;
    else if (i1 >= w) i1 = w - 1;
    if (j0 < 0) j0 = 0;
    else if (j1 >= h) j1 = h - 1;
    unsigned char c = (unsigned char)u.i;
    for (int i = i0; i < i1; i++)
        for (int j = j0; j < j1; j++)
            rows[i].b[j] = c;
}
#pragma code_seg()






