struct Vtx_007AB630 { float x, y, z; unsigned char b, g, r, a; };
struct DrawCtx_007AB630 { void SetRenderState(void* st); void SetVertexBuffer(int fmt, int n, Vtx_007AB630* v); void DrawPrims(int type, int start, int n); };
struct Terr_007AB630 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual float cell(); virtual int w(); virtual int d();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual float h(); };
extern Terr_007AB630* DAT_00b43cf8_007AB630;
struct RTV_007AB630 { char pad_u1[0xc]; char st[4]; char Update(DrawCtx_007AB630* c); };
#pragma code_seg(".text$007AB630")
char RTV_007AB630::Update(DrawCtx_007AB630* c)
{
    Terr_007AB630* t = DAT_00b43cf8_007AB630;
    c->SetRenderState(st);
    float h = t->h();
    float fw = (float)t->w();
    float fw_ip267 = t->cell() * fw;
    float fd = (float)t->d();
    fd = t->cell() * fd;
    Vtx_007AB630 v[4];
    v[0].x = 0;
    v[0].y = h;
    v[0].z = 0;
    v[0].b = 0;
    v[0].g = 0;
    v[0].r = 0x40;
    v[0].a = 0xff;
    v[1].x = 0;
    v[1].y = h;
    v[1].z = fd;
    v[1].b = 0;
    v[1].g = 0;
    v[1].r = 0x40;
    v[1].a = 0xff;
    v[2].x = fw_ip267;
    v[2].y = h;
    v[2].z = fd;
    v[2].b = 0;
    v[2].g = 0;
    v[3].x = fw_ip267;
    v[2].r = 0x40;
    v[3].y = h;
    v[2].a = 0xff;
    v[3].z = 0;
    v[3].b = 0;
    v[3].g = 0;
    v[3].r = 0x40;
    v[3].a = 0xff;
    c->SetVertexBuffer(1, 4, v);
    c->DrawPrims(6, 0, 4);
    return 1;
}
#pragma code_seg()
