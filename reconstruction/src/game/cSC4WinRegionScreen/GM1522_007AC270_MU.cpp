//@@block 007AC270
extern "C" char *strncpy(char *, const char *, unsigned);
struct Z { virtual void d0_007AC270(); virtual void d1_007AC270(); virtual void d2_007AC270(); virtual void d3_007AC270(); virtual void d4_007AC270();  virtual char *Name(); };
struct Y { virtual void d0_007AC270(); virtual void d1_007AC270(); virtual void d2_007AC270();  virtual Z *GetZ(); };
struct X { virtual void d0_007AC270(); virtual void d1_007AC270(); virtual void d2_007AC270(); virtual void d3_007AC270(); virtual void d4_007AC270(); virtual void d5_007AC270(); virtual void d6_007AC270(); virtual void d7_007AC270();  virtual Y *GetY(); };
struct Pref7AC270_007AC270 { char name[0x40]; int f0, f1; };
struct G_007AC270 { char pad_0xad[0xebc]; Pref7AC270_007AC270 pref; };
struct M {
virtual void d0_007AC270(); virtual void d1_007AC270(); virtual void d2_007AC270(); virtual void d3_007AC270(); virtual void d4_007AC270(); virtual void d5_007AC270(); virtual void d6_007AC270(); virtual void d7_007AC270(); virtual void d8_007AC270(); virtual void d9_007AC270(); virtual void d10_007AC270(); virtual void d11_007AC270(); virtual void d12_007AC270(); virtual void d13_007AC270(); virtual void d14_007AC270(); virtual void d15(); virtual void d16(); virtual void Fin();
virtual void d18_007AC270(); virtual void d19_007AC270(); virtual void d20_007AC270(); virtual void d21_007AC270(); virtual void d22_007AC270(); virtual void d23_007AC270(); virtual void d24_007AC270(); virtual void d25_007AC270(); virtual void d26_007AC270(); virtual void d27_007AC270(); virtual void d28_007AC270(); virtual void d29_007AC270(); virtual void d30_007AC270(); virtual void d31_007AC270(); virtual void d32_007AC270(); virtual void d33_007AC270(); virtual X *GetX();
virtual void d35_007AC270(); virtual void d36_007AC270(); virtual void d37_007AC270(); virtual G_007AC270 *GetG();
};

extern M *DAT_00b43c94_007AC270;
#pragma code_seg(".text$007AC270")
void Go_007AC270_007AC270()
{
    M *m = DAT_00b43c94_007AC270;
    Z *z = m->GetX()->GetY()->GetZ();
    Pref7AC270_007AC270 *p = &m->GetG()->pref;
    strncpy(p->name, z->Name(), 0x40);
    p->f0 = 0x80000000;
    p->f1 = 0x80000000;
    m->Fin();
}
#pragma code_seg()




