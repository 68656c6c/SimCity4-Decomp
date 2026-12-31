#define VQ_(a,b) a##b
#define VQ(a,b) VQ_(a,b)
#define W1_ virtual void VQ(vs1015_,__COUNTER__)();
#define W4_ W1_ W1_ W1_ W1_
#define W16_ W4_ W4_ W4_ W4_
#define W64_ W16_ W16_ W16_ W16_
extern float DAT_00a81054;
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
struct Aems_3dc0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Start(int); virtual void Stop(int); };
Aems_3dc0* __cdecl Aems_602640();
struct Ctl_3dc0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Off(int); virtual void On(int); };
struct HV_3dc0 {
    float x, y, z;
    __forceinline void Norm()
    {
        float c = z, b = y, a = x;
        float l2 = a * a + b * b + c * c;
        if (l2 > DAT_00a81054)
        {
            float f = DAT_00a81054 / (float)sqrt(l2);
            x *= f; y *= f; z *= f;
        }
    }
};
struct HD_3dc0 { char pad_u1[4]; int state; char pad_0x8[0xd0 - 8]; HV_3dc0 v0; char pad_0xdc[0xe4 - 0xdc]; HV_3dc0 v1; char pad_0xf0[0x1cc - 0xf0]; int f1cc; };
struct Heli_3dc0 {
    W64_ W4_ W4_ W4_ W1_ virtual void Slot77(bool on);
    char pad_0x4[0x1e8 - 4]; char f1e8; char pad_0x1e9[0x22c - 0x1e9]; Ctl_3dc0 b22c; char pad_0x230[0x240 - 0x230]; Ctl_3dc0 a240;
    char pad_0x244[0x254 - 0x244]; HD_3dc0* d; char pad_u2[4]; char f25c;
    void SetState(int st);
};
#pragma code_seg(".text$00533DC0")
void Heli_3dc0::SetState(int st)
{
    switch (st)
    {
    case 0:
        d->f1cc = 0;
        f25c = 0;
        d->v0.Norm();
        d->v1.Norm();
        if (f1e8)
        {
            Aems_3dc0* s = Aems_602640();
            s->Stop(9);
            s->Stop(8);
            s->Stop(10);
            s->Start(10);
        }
        break;
    case 1:
        d->f1cc = 1;
        break;
    case 4:
        d->f1cc = 1;
        if (f1e8)
        {
            Aems_602640()->Start(9);
        }
        break;
    }
    d->state = st;
    Slot77(d->f1cc != 0);
    if (d->f1cc == 0)
    {
        a240.On(1);
        b22c.Off(0);
    }
    else
    {
        a240.Off(0);
        b22c.On(1);
    }
}
#pragma code_seg()










