struct Bind981m { int *p; int frames; void Release(); };
struct TKey981m { int t, g, i; };
struct Fac981m {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Find(TKey981m *k, Bind981m **out); };
struct Fw981m {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char GetSysServ(unsigned a, unsigned b, void *out); };
Fw981m *RZGetFramework981m();
struct SSP981m {
    Fac981m *p;
    SSP981m() { p = 0; Fw981m *fw = RZGetFramework981m(); if (fw) fw->GetSysServ(0x1ac0e11a, 0xfac0e219, &p); }
    ~SSP981m();
};
extern void *DAT_00b43ca4;
void ReleaseCurrentTexture981m(void *g, int id);
extern int DAT_00aa4f20[];
extern int DAT_00aa4f3c[];
struct Py981m {
    char pad_u1[0x70]; int m70; int m74; char pad_0x78[0x144 - 0x78]; Bind981m *m144; int m148;
    char BuildMySimTexture();
    bool RebuildCurrentTexture();
};
#pragma code_seg(".text$005F1610")
bool Py981m::RebuildCurrentTexture()
{
    if (m144) {
        m144->Release();
        m144 = 0;
    } else if (m148 && DAT_00b43ca4) {
        ReleaseCurrentTexture981m(DAT_00b43ca4, m148);
    }
    SSP981m fac;
    int inst = 0;
    switch (m74) {
    case 0: case 6: inst = DAT_00aa4f20[m70]; break;
    case 1: case 5: inst = DAT_00aa4f3c[m70]; break;
    case 4: inst = 1; break;
    }
    if (m74 != 4) {
        TKey981m k;
        k.t = 0x7ab50e44; k.g = 0x1abe787d; k.i = inst;
        fac.p->Find(&k, &m144);
        if (m144) m148 = *m144->p;
    } else {
        BuildMySimTexture();
    }
    return m148 != 0;
}
#pragma code_seg()









