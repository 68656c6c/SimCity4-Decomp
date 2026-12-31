struct D1Col_007C3400 { unsigned char b, g, r, a; };
struct D1Vert_007C3400 { float x, y, z; unsigned char b, g, r, a; };
struct D1Ctx_007C3400 {
    void EnableTextureStateFlag(int a, int b);
    void EnableDepthTestFlag(int a);
    int SetDepthFunc(int a);
    void EnableDepthMaskFlag(bool a);
    void EnableColorMaskFlag(bool a);
    void DrawPrims(int a, int b, int n, D1Vert_007C3400 *v);
};
extern unsigned int g_b0dc24_007C3400;
__forceinline unsigned char D1ToB_007C3400(float f)
{
    float t = f + 49152.0f;
    unsigned int i = *(unsigned int *)&t - 0x47400000;
    return (unsigned char)((unsigned char)i - (unsigned char)(i >> 8));
}
struct D1Rend_007C3400 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void Prepare_007C3400();
    char pad_0x4[0x11c - 4];
    D1Ctx_007C3400 *ctx;
    void DrawViewportRectangle(const int *rc, const float *col, bool depthMask, bool useColor);
};
#pragma code_seg(".text$007C3400")
void D1Rend_007C3400::DrawViewportRectangle(const int *rc, const float *col, bool depthMask, bool useColor)
{
    D1Col_007C3400 c;
    if (useColor)
    {
        c.r = D1ToB_007C3400(col[0]);
        c.g = D1ToB_007C3400(col[1]);
        c.b = D1ToB_007C3400(col[2]);
        c.a = D1ToB_007C3400(col[3]);
    }
    else
    {
        *(unsigned int *)&c = g_b0dc24_007C3400;
        D1Col_007C3400 c_22 = c;
    }
    D1Vert_007C3400 v[4];
    v[0].x = (float)rc[0];
    v[0].y = (float)rc[1];
    v[0].z = -32500.0f;
    v[0].r = c.r;
    v[0].b = c.b;
    v[0].g = c.g;
    v[0].a = c.a;
    v[1].x = (float)rc[0];
    v[1].y = (float)rc[3];
    v[1].z = -32500.0f;
    v[1].r = c.r;
    v[1].b = c.b;
    v[1].g = c.g;
    v[1].a = c.a;
    v[2].x = (float)rc[2];
    const int * c_42;
    c_42 = rc;
    v[2].y = (float)c_42[1];
    v[2].z = -32500.0f;
    v[2].r = c.r;
    v[2].b = c.b;
    v[2].g = c.g;
    v[2].a = c.a;
    v[3].x = (float)rc[2];
    v[3].y = (float)rc[3];
    v[3].z = -32500.0f;
    v[3].r = c.r;
    v[3].b = c.b;
    v[3].g = c.g;
    v[3].a = c.a;
    ctx->EnableTextureStateFlag(0, 0);
    ctx->EnableDepthTestFlag(1);
    ctx->SetDepthFunc(7);
    ctx->EnableDepthMaskFlag(depthMask);
    ctx->EnableColorMaskFlag(useColor);
    Prepare_007C3400();
    ctx->DrawPrims(1, 1, 4, v);
}
#pragma code_seg()
