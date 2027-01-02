#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Scr { V4 V1 V1 virtual int Get6(); virtual void Set7(int); V4 V1 V1 virtual bool F14(int); V4 V4 virtual float F23(int); V4 V1 V1 V1 virtual void F31(double); V4 V4 V1 V1 V1 virtual void F43(int); V4 V1 V1 V1 virtual void F51(int, int); V16 V1 V1 V1 virtual bool F71(int); };
struct Sit {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool Has(int);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual int G30(); };
struct Rst { V64 V4 virtual void R(); };
struct Prm { int a, b; float f8; };
struct Tmpl { Prm* GetParams(); };
struct Grp { V64 V1 V1 V1 virtual Tmpl* G67(); };
struct CSM {
	char pad_u1[0x24]; Scr* f24; char pad_0x28[0x9f4 - 0x28]; Sit* f9f4; char pad_0x9f8[0xa4c - 0x9f8]; Grp* fa4c;
	char pad_0xa50[0xaf4 - 0xa50]; int faf4; Rst* faf8;
	float GetDist(int); float GetTimeLimitSecondsFromScript();
};
#pragma code_seg(".text$00526EF0")
float CSM::GetTimeLimitSecondsFromScript()
{
    float r;
    r = 60.0f;
    if (f9f4 != 0 && fa4c != 0 && faf4 != -2 && f24 != 0)
    {
        Sit* c_12 = f9f4;
        if (c_12->Has(0x20) && faf8 != 0)
        {
            Rst* c_55 = faf8;
            c_55->R();
        }
        int saved = f24->Get6();
        f24->F43(faf4);
        if (f24->F71(-1))
        {
            Scr* c_185 = f24;
            c_185->F43(f9f4->G30());
            double d_1 = GetDist(1);
            f24->F31(d_1);
            float v = 0.022222225f;
            Tmpl* t = fa4c->G67();
            Prm* p;
            if (!(0 == t || (p = t->GetParams()) == 0))
            {
                v = p->f8;
            }
            f24->F31((double)(v * 1000.0f));
            f24->F51(3, 1);
            if (f24->F14(-1))
            {
                r = f24->F23(-1);
            }
        }
        f24->Set7(saved);
    }
    return r;
}
#pragma code_seg()



