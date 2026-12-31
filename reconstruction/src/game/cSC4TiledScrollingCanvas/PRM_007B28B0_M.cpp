#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V2 V1 V1
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G991_Rect { int l, t, r, b; };
struct G991_Obj { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Begin(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void SetRect(G991_Rect*); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void End(); };
struct G991_P { virtual bool QI(unsigned, void*); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual G991_Obj* GetObj(); virtual void Done(); };
struct G991_Win { virtual bool QI(unsigned, void*);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual int GetHeight(); };
struct G991_W28 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual G991_Win* GetWin(); };
struct G991_R30 { V64 V8 V2 virtual void SetViewport(int, int, int, int); V1 virtual void GetViewport(G991_Rect*); };
struct G991_Ctx { char unknown_0x00[0x28]; G991_W28* m28; int m2c; G991_R30* m30; void SetDefaultRenderStateUnilaterally(); };
struct G991_Gfx {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Unlock(); virtual void vfn_0x64(); virtual void Lock(); };
extern G991_Gfx* g991_gfx;
struct G991_Canvas { void Render(G991_Win*, int, int); bool Update(G991_Ctx*); };
#pragma code_seg(".text$007B28B0")
bool G991_Canvas::Update(G991_Ctx* ctx)
{
    g991_gfx->Lock();
    G991_Win* w = ctx->m28->GetWin();
    G991_P* p = 0;
    G991_Rect r;
    ctx->m30->GetViewport(&r);
    if (p)
    {
        G991_P* t = p;
        p = 0;
        t->Release();
    }
    if (w->QI(0xab300b2b, &p))
    {
        G991_Obj* o = p->GetObj();
        int a = w->GetHeight() - r.b;
        int b = w->GetHeight() - r.t;
        o->Begin();
        {
            G991_Rect r2;
            r2.l = r.l;
            r2.t = a;
            r2.r = r.r;
            r2.b = b;
            o->SetRect(&r2);
        }
        Render(w, 0, 0);
        o->End();
        p->Done();
    }
    g991_gfx->Unlock();
    ctx->m30->SetViewport(r.l, r.t, r.r - r.l, r.b - r.t);
    ctx->SetDefaultRenderStateUnilaterally();
    if (p)
    {
        p->Release();
    }
    return true;
}
#pragma code_seg()
