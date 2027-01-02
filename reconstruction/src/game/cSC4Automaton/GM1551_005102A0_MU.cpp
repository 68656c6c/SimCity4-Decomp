

#define D5102(n) virtual void d##n();
#define D5102x4_005102A0(n) D5102(n##0) D5102(n##1) D5102(n##2) D5102(n##3)
#define D5102x16_005102A0(n) D5102x4_005102A0(n##0) D5102x4_005102A0(n##1) D5102x4_005102A0(n##2) D5102x4_005102A0(n##3)
struct G_5102_005102A0 { virtual void g0_005102A0(); virtual void AddRef(); virtual void Release(); };
struct T_5102_005102A0 : virtual G_5102_005102A0 {
    D5102x16_005102A0(a)
    virtual void SetX(int x);
    virtual void t17_005102A0();
    virtual void SetY(int a, int b);
};
struct Ref_5102_005102A0 {
    T_5102_005102A0 *p;
    Ref_5102_005102A0 &operator=(T_5102_005102A0 *q)
    {
        T_5102_005102A0 *o = p;
        if (q != o)
        {
            if (q) q->AddRef();
            p = q;
            if (o) o->Release();
        }
        return *this;
    }
    operator T_5102_005102A0 *() const { return p; }
    T_5102_005102A0 *operator->() const { return p; }
};
struct O_5102_005102A0 { char unknown_0x00[0x28]; Ref_5102_005102A0 m28; char b2c; int i30; };
struct Au_5102_005102A0 {
    D5102x16_005102A0(a) D5102x16_005102A0(b) D5102x16_005102A0(c) D5102x4_005102A0(d)
    virtual bool Can(int a, int b, int c, int d, int e, int f, int g);
    virtual void e1_005102A0(); virtual void e2_005102A0(); virtual void e3_005102A0();
    virtual O_5102_005102A0 *GetO_005102A0();
    T_5102_005102A0 *AddModelInstance_005102A0(int a);
    bool AttachAnim(int a1, int a2, char a3, int a4);
};
#pragma code_seg(".text$005102A0")
bool Au_5102_005102A0::AttachAnim(int a1, int a2, char a3, int a4)
{
    bool r = false;
    if (Can(0x13, 0, a4, 0, 0, 0, 0))
    {
        O_5102_005102A0 *o = GetO_005102A0();
        o->b2c = a3;
        o->i30 = a2;
        o->m28 = AddModelInstance_005102A0(a1);
        if (o->m28)
        {
            o->m28->SetX(a2);
            o->m28->SetY(1, 0);
            r = true;
        }

    }
    return r;
}
#pragma code_seg()











