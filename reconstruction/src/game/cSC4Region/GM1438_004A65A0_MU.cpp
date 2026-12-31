#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct T4A_004A65A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char *s6(); virtual int s7(); };
struct S4A_004A65A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual T4A_004A65A0 *s5(); };
struct G4A_004A65A0 { V16 V16 V1 V1 virtual S4A_004A65A0 *s34(); };
struct R4A_004A65A0 {
    char *b, *e, *c;
    void FUN_00407fa0(char *, char *, char *);
    void FUN_004081d0(char *, char *, char *);
    void FUN_00408420(char *, char *, char *);
};
struct Str4A_004A65A0 { void *vt; R4A_004A65A0 r; int f; };
struct N4A_004A65A0 { char unknown_0x00[0xc]; int key; };
extern char PTR_FUN_00a80810_004A65A0;
extern G4A_004A65A0 *DAT_00b43c94_004A65A0;
extern char *PTR_s_region_ini_00b0954c_004A65A0;
extern char *PTR_s_config_bmp_00b09564_004A65A0;
R4A_004A65A0 *FUN_0044d440_004A65A0(R4A_004A65A0 *, void *, char);
R4A_004A65A0 *FUN_0041e270_004A65A0(R4A_004A65A0 *, R4A_004A65A0 *, char *);
void RZSTLFree(void *block);
char FUN_0091a1a6_004A65A0(void *);
char FUN_0091bf93_004A65A0(void *, int);
struct C4A_004A65A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void s9_004A65A0();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void s14_004A65A0(int *);
    char unknown_0x04[0x1c]; char m20[0x34]; std::vector<N4A_004A65A0 *> m54; int m60;
    __forceinline N4A_004A65A0 *First()
    {
        for (unsigned i = 0; i < m54.size(); i++)
        {
            if (m54[i])
                return m54[i];
        }
        return 0;
    }
    void Delete();
};
#pragma code_seg(".text$004A65A0")
void C4A_004A65A0::Delete()
{
    int key;
    char al;
    R4A_004A65A0 tmp;
    Str4A_004A65A0 s1, s3, s2;
    if (m60 != 0)
    {
        do
        {
            key = First()->key;
            s14_004A65A0(&key);
        }
        while (m60 != 0);
    }
    T4A_004A65A0 *dir = DAT_00b43c94_004A65A0->s34()->s5();
    int len = dir->s7();
    char *d = dir->s6();
    s1.r.b = 0;
    s1.r.e = 0;
    s1.r.c = 0;
    s1.r.FUN_00407fa0(d, d + len, &al);
    ((*(void * *)&s1.vt)) = &PTR_FUN_00a80810_004A65A0;
    s1.f = 0;
    R4A_004A65A0 *x = FUN_0044d440_004A65A0(&tmp, m20 ? m20 + 4 : 0, 0x5c);
    s1.r.FUN_004081d0(x->b, x->e, &al);
    if (tmp.b)
    {
        RZSTLFree(tmp.b);
    }
    x = FUN_0041e270_004A65A0(&tmp, &s1.r, PTR_s_region_ini_00b0954c_004A65A0);
    s2.r.b = 0;
    s2.r.e = 0;
    s2.r.c = 0;
    s2.r.FUN_00408420(x->b, x->e, &al);
    (s2.vt) = &PTR_FUN_00a80810_004A65A0;
    s2.f = 0;
    if (tmp.b)
    {
        RZSTLFree(tmp.b);
    }
    x = FUN_0041e270_004A65A0(&tmp, &s1.r, PTR_s_config_bmp_00b09564_004A65A0);
    s3.r.b = 0;
    s3.r.e = 0;
    s3.r.c = 0;
    s3.r.FUN_00408420(x->b, x->e, &al);
    (s3.vt) = &PTR_FUN_00a80810_004A65A0;
    s3.f = 0;
    if (tmp.b)
    {
        RZSTLFree(tmp.b);
    }
    FUN_0091a1a6_004A65A0(&s2);
    FUN_0091a1a6_004A65A0(&s3);
    FUN_0091bf93_004A65A0(&s1, 1);
    s9_004A65A0();
    (s3.vt) = &PTR_FUN_00a80810_004A65A0;
    if (s3.r.b)
    {
        RZSTLFree(s3.r.b);
    }
    ((*(void * *)&s2.vt)) = &PTR_FUN_00a80810_004A65A0;
    if (s2.r.b)
    {
        RZSTLFree(s2.r.b);
    }
    s1.vt = &PTR_FUN_00a80810_004A65A0;
    if (s1.r.b)
    {
        RZSTLFree(s1.r.b);
    }
}
#pragma code_seg()
