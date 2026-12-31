struct P {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int Get(unsigned);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48();
    virtual void Set(unsigned, float); };
struct MO {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void SetA(float); virtual void SetB(float); };
struct Map { MO** Get(const unsigned&); };
struct C3 { float a, r, g, b; };
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetColor(C3*, unsigned, int);
    char unknown_0x04[0x4c]; Map m;
    void Func(P*, unsigned, float);
};
#pragma code_seg(".text$006A6AF0")
void S::Func(P* p, unsigned id, float scale)
{
    switch (id)
    {
        case 0x3110:
        case 0x3120:
        case 0x3130:
        case 0x3320:
        case 0x3330:
        case 0x4100:
        case 0x4200:
        case 0x4300:
        case 0x4400:
        break;
        default:
        return;
    }
    unsigned id1 = id + 1;
    int a = p->Get(id);
    int b = p->Get(id1);
    float v = (a > 0 ? (float)b / a : 0.8f) * scale;
    int k = id1 + 0x10000;
    (*m.Get(k))->SetA(v);
    p->Set(id1, v);
    C3 c;
    GetColor(&c, id1, 0);
    float cr = c.r * v;
    float cg = c.g * v;
    float cb = c.b * v;
    k = 0x12010;
    (*m.Get(k))->SetB(cr);
    p->Set(0x2010, cr);
    k = 0x12020;
    (*m.Get(k))->SetB(cg);
    p->Set(0x2020, cg);
    k = 0x12030;
    (*m.Get(k))->SetB(cb);
    p->Set(0x2030, cb);
}
#pragma code_seg()
