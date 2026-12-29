//@@block 006A6AF0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct P { V4 V4 V1 virtual int Get(unsigned); V4 V4 V1 virtual void Set(unsigned, float); };
struct MO { V16 virtual void SetA(float); virtual void SetB(float); };
struct Map { MO** Get(const unsigned&); };
struct C3 { float a, r, g, b; };
struct S {
    V4 V4 virtual void GetColor(C3*, unsigned, int);
    char pad_0xad[0x4c]; Map m;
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
