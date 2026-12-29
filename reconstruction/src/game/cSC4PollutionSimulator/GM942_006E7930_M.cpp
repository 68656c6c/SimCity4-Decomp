//@@block 006E7930
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct F6Srv { V4 V4 V4 virtual void Set(unsigned, unsigned); };
struct F6Air { V4 V4 V1 V1 virtual float* Value(); };
struct F6Curve { float* data; char pad_0xad[12]; F6Curve(); __forceinline ~F6Curve(); char Setup(unsigned*, unsigned); float Get(float); };
extern "C" void FUN_0090cf63(void*);
__forceinline F6Curve::~F6Curve() { if (data) FUN_0090cf63(data); }
extern F6Srv* DAT_00b43dc0;
extern "C" char FUN_005f98c0(unsigned, int, int, int, int, int);
struct F6Sim {
    char pad_0xad0[0xd8]; F6Air* m_d8; char pad_0xdc[0x100 - 0xdc];
    unsigned m_100, m_104, m_108, m_10c, m_110, m_114, m_118, m_11c, m_120, m_124; unsigned short m_128; char pad_0x12a[0x138 - 0x12a]; char m_138; char pad_0xad3[3]; unsigned m_13c;
    char pad_0x140[0x208 - 0x140]; char m_208, m_209, m_20a, m_20b; char pad_0x20c[0x228 - 0x20c]; float m_228;
    void CalcRecycling();
    void EndOfCycle();
};
#pragma code_seg(".text$006E7930")
void F6Sim::EndOfCycle()
{
    unsigned avg = 0;
    CalcRecycling();
    unsigned x = m_13c;
    unsigned n = m_120;
    m_138 = x != 0;
    if (n > 0)
    {
        m_100 = m_108 / n;
        m_104 = m_10c / n;
        m_128 = (unsigned short)(x / n);
        avg = m_124 * 100 / n;
    }
    else
    {
        m_100 = 0;
        m_104 = 0;
        m_128 = 0;
    }
    m_118 = m_110;
    m_11c = m_114;
    F6Srv* srv = DAT_00b43dc0;
    srv->Set(0xa1100e8, m_100);
    srv->Set(0xea110130, m_104);
    srv->Set(0xea110134, m_128);
    srv->Set(0xea110137, m_124);
    srv->Set(0xea110138, m_100 + avg);
    m_124 = 0;
    m_120 = 0;
    m_114 = 0;
    m_110 = 0;
    m_10c = 0;
    m_108 = 0;
    if (m_208)
        FUN_005f98c0(0xda6dd35d, 0, 0, 0, 0, 0);
    if (m_209)
        FUN_005f98c0(0xfa6dd0bb, 0, 0, 0, 0, 0);
    if (m_20a)
        FUN_005f98c0(0x5a6dd1aa, 0, 0, 0, 0, 0);
    if (m_20b)
        FUN_005f98c0(0xda6dd2cb, 0, 0, 0, 0, 0);
    m_208 = 0;
    m_209 = 0;
    m_20a = 0;
    m_20b = 0;
    F6Curve c;
    unsigned key[3];
    key[0] = 0x6534284a;
    key[1] = 0xe7e2c2db;
    key[2] = 0xc911e35b;
    c.Setup(key, 0x6911e2df);
    float g = c.Get(*m_d8->Value() * 100.0f);
    m_228 = g * 0.01f;
    FUN_005f98c0(0xea418d8f, 8, 0, 0, 0, 0);
}
#pragma code_seg()






