//@@block 006E1240
struct O { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual int Cnt(void* a); };
struct K_006E1240 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void* Get(); };
struct Nd_006E1240 { Nd_006E1240* next; Nd_006E1240* prev; K_006E1240* k; };
void __cdecl FUN_005fd480_006E1240(void* o, unsigned id, unsigned* out);
void __cdecl FUN_005fe3c0_006E1240(void* o, unsigned id, int v);
inline int Rnd_006E1240(float f) { f += 12582912.0f; return *(int*)&f - 0x4b400000; }
struct P : O { char pad_0x4[0xd4 - 4]; Nd_006E1240* m_d4; int m_d8; int m_dc; int m_e0; void FUN_006e06e0_006E1240(float* out, void* o); void F(); };
#pragma code_seg(".text$006E1240")
void P::F()
{
    Nd_006E1240* h = m_d4;
    m_d8 = 0;
    m_dc = 0;
    for (Nd_006E1240* n = h->next; n != h; n = n->next)
    {
        K_006E1240* k = n->k;
        m_d8 += Cnt(k);
    }
    float sc = 0.0f;
    int total = m_d8;
    if (total > 0)
    {
        if (m_e0 <= total)
            sc = (float)m_e0 / (float)total;
        else
            sc = 1.0f;
    }
    Nd_006E1240* hh = m_d4;
    for (Nd_006E1240* n = hh->next; n != hh; n = n->next)
    {
        void* o = n->k->Get();
        unsigned c = 0;
        FUN_005fd480_006E1240(o, 0x48d71ee0, &c);
        float f2;
        FUN_006e06e0_006E1240(&f2, o);
        c = Rnd_006E1240((float)c * f2);
        unsigned b = Rnd_006E1240((float)c * sc);
        FUN_005fe3c0_006E1240(o, 0x48d71ee1, b);
        m_dc += b;
    }
}
#pragma code_seg()
