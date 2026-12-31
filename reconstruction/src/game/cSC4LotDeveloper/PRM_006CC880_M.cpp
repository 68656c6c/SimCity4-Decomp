#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct X7 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual float Height(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual char Kind();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual char Get27(int); };
struct O7 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual X7* GetX(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual unsigned Flags();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Done();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual int Count(); };
struct C7 {
    V16 V4 V4 V4 V1 V1 virtual float Calc(O7*, char);
    V4 V4 V4 V1 V1 virtual void Finish(O7*, char);
    V4 V4 virtual void Apply(O7*, X7*, char, int, int);
    V4 V1 V1 virtual void A61(O7*); virtual void A62(O7*);
    char UpdateAlt(O7*);
    char UpdateLotElements(O7* o, int mode);
};
#pragma code_seg(".text$006CC880")
char C7::UpdateLotElements(O7* o, int mode)
{
    if (o->Count() >= 2)
    {
        char changed;
        changed = 0;
        if (o->Flags() & 3)
        {
            A61(o);
            A62(o);
        }
        else
        {
            if (mode != 5)
            {
                X7* x = o->GetX();
                if (x)
                {
                    char a_4 = x->Kind();
                    float h = Calc(o, a_4);
                    if (x->Height() < h)
                    {
                        char a_53 = x->Get27(7);
                        Apply(o, x, a_53, 0, 1);
                        changed = 1;
                    }
                    if ((float)fabs(h) > 0.25f)
                    {
                        UpdateAlt(o);
                    }
                }
            }
        }
        Finish(o, changed);
        o->Done();
    }
    return 1;
}
#pragma code_seg()
