struct PC { int a, b; };
struct Buf {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool Lock(int); virtual void Unlock(int); virtual void vfn_0x20(); virtual int W(); virtual int H();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual PC* GetPC(void*);
    virtual void vfn_0x40();
    virtual int Bpp();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual int Data(); virtual int Pitch(); };
struct Src { int data; int pc[2]; };
struct TD { int a, b, w, h, stride; int f1, f2; Src* src; };
struct Fac { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Create(TD*, void*); };
struct Com {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSvc(unsigned, unsigned, Fac**); };
struct SSP { Fac* p; void Dtor(); };
extern "C" Com* FUN_008793ec();
extern "C" char FUN_0080a720(int, int, int*, int*);
#pragma code_seg(".text$0080A7C0")
bool CreateTextureFromBuffer(Buf* b, void* out, int* r)
{
    bool ok = false;
    SSP f;
    f.p = 0;
    Com* c = FUN_008793ec();
    if (c)
    {
        c->GetSvc(0x1ac0e11a, 0xfac0e219, &f.p);
    }
    if (0 != out && b != 0 && b->Lock(0x8040))
    {
        int data = b->Data();
        int w = b->W();
        int h = b->H();
        int pitch = b->Pitch();
        Src s;
        s.data = b->Bpp();
        s.pc[0] = pitch / s.data;
        if (r != 0)
        {
            w = r[2] - r[0];
            h = r[3] - r[1];
            data = r[0] * s.data + data + r[1] * pitch;
        }
        TD d;
        d.a = 1;
        d.b = 1;
        d.stride = s.pc[0];
        s.data = data;
        d.w = w;
        d.h = h;
        PC* pc = b->GetPC(s.pc);
        FUN_0080a720(pc->a, pc->b, &d.f1, &d.f2);
        d.src = &s;
        ok = f.p->Create(&d, out);
        b->Unlock(0x8040);
    }
    f.Dtor();
    return ok;
}
#pragma code_seg()




