extern const float DAT_00ab3bdc;
struct G30g_Img { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual unsigned Width(); virtual unsigned Height();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual unsigned char Pixel(int x, int y); };
struct G30g_Cell { float h; char pad_u1[0x20]; };
extern float g30g_k15;
__forceinline int G30g_Rnd(float f) { float t = (f - 0.5f) + DAT_00ab3bdc; int r = *(int*)&t - 0x4b400000; if (f == (float)(r + 1)) r = r + 1; return r; }
struct G30g_T {
    char pad_u2[0x38]; unsigned w; unsigned h; char pad_0x40[0x2c]; G30g_Cell* cells; char pad_0x70[0x10]; char loaded;
    bool CreateFromGrayScaleImage(G30g_Img* img);
};
#pragma code_seg(".text$00740D60")
bool G30g_T::CreateFromGrayScaleImage(G30g_Img* img)
{
    unsigned iw = img->Width();
    if (iw < 1) return false;
    float sx = (float)iw / (float)w;
    unsigned ih = img->Height();
    if (ih < 1) return false;
    float sy = (float)ih / (float)h;
    unsigned y = 0;
    float fy = 0.0f;
    for (; y < h; y++) {
        int iy = G30g_Rnd(fy);
        unsigned x = 0;
        float fx = 0.0f;
        for (; x < w; x++) {
            int ix = G30g_Rnd(fx);
            unsigned char v = img->Pixel(ix, iy);
            cells[w * y + x].h = (float)(int)v * g30g_k15;
            fx = fx + sx;
        }
        fy = fy + sy;
    }
    img->Release();
    loaded = 1;
    return true;
}
#pragma code_seg()






