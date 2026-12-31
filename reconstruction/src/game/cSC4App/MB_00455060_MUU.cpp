#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern void* PTR_FUN_00a80810_00455060_00455060;
struct In { char* b; char* e; char* c; void FUN_00407fa0(const char*, const char*, char*); };
struct Str_00455060_00455060 {
  void* vt; In s; int rc;
  __forceinline void init() { s.b = 0; s.e = 0; s.c = 0; char* p = (char*)RZSTLAlloc(8); s.c = p + 8; s.b = p; s.e = p; *p = 0; vt = &PTR_FUN_00a80810_00455060_00455060; rc = 0; }
  __forceinline void init2(const char* a, const char* z, char* al) { s.b = 0; s.e = 0; s.c = 0; s.FUN_00407fa0(a, z, al); vt = &PTR_FUN_00a80810_00455060_00455060; rc = 0; }
  __forceinline void fini() { vt = &PTR_FUN_00a80810_00455060_00455060; if (s.b != 0) RZSTLFree(s.b); }
};
struct Ini_00455060_00455060 {
  char unknown_0x00[0x3c];
  void FUN_0091ce6e();
  void FUN_0091cde3();
  void FUN_0091cb95(Str_00455060_00455060*);
  char FUN_0091cbb3(Str_00455060_00455060*, Str_00455060_00455060*, Str_00455060_00455060*);
  char FUN_0091d168(Str_00455060_00455060*, Str_00455060_00455060*, Str_00455060_00455060*);
};
struct Sel_00455060_00455060 { int a; int b; int c; int d; int e; };
struct W {
  V1 virtual void a1(); virtual void a2(); V1 virtual void a4();
  V16 V16 V4 virtual int a41(); virtual int a42();
  V4 V4 V4 V1 virtual void a56(int, int);
  V4 V4 V1 V1 V1 virtual void a68(int, int);
  W* FUN_0079d810();
  unsigned FUN_0079dbb0(Str_00455060_00455060*);
  bool FUN_0079db60(Str_00455060_00455060*);
  char FUN_0079d650(Sel_00455060_00455060*);
};
struct Top_00455060_00455060 {
  V1 V1 V1 virtual W* a3();
  V16 V1 V1 V1 virtual void a23(W*);
  V16 V1 virtual int a41(W*);
};
struct G1_00455060_00455060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual void a29(Str_00455060_00455060*); };
struct G2_00455060_00455060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void a6(W*); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void a10(W*, int); };
struct Par_00455060_00455060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void a13(int); };
Top_00455060_00455060* FUN_00913c46_00455060_00455060();
extern G1_00455060_00455060* DAT_00b43c94_00455060_00455060;
extern G2_00455060_00455060* DAT_00b43ce0_00455060_00455060;
#pragma code_seg(".text$00455060")
char FUN_00455060_00455060_00455060(Par_00455060_00455060* par)
{
    char flag;
    Ini_00455060_00455060 ini;
    Str_00455060_00455060 s1, s2, s3, s4;
    Sel_00455060_00455060 sel;
    flag = 0;
    ini.FUN_0091ce6e();
    s1.init();
    s2.init2("Settings", "Settings" + 8, &flag);
    s3.init2("Terrain Load/Save Location", "Terrain Load/Save Location" + 26, &flag);
    s4.init();
    if (DAT_00b43c94_00455060_00455060 != 0)
    {
        DAT_00b43c94_00455060_00455060->a29(&s1);
        ini.FUN_0091cb95(&s1);
        ini.FUN_0091cbb3(&s2, &s3, &s4);
    }
    void* mem = operator new(0xf0);
    W* w;
    if (mem != 0)
    {
        w = ((W*)mem)->FUN_0079d810();
    }
    else
    {
        w = 0;
    }
    w->a1();
    w->a68(0x10000, 1);
    w->a68(0x100, 1);
    w->FUN_0079dbb0(&s4);
    w->a4();
    Top_00455060_00455060* top = FUN_00913c46_00455060_00455060();
    W* parent = top->a3();
    if (0 != parent)
    {
        int x = (parent->a41() - (w->a41())) / 2;
        int y = (parent->a42() - (w->a42())) / 2;
        w->a56(x, y);
    }
    DAT_00b43ce0_00455060_00455060->a10(w, 1);
    if (top->a41(w) != 0)
    {
        w->FUN_0079db60(&s4);
        ini.FUN_0091d168(&s2, &s3, &s4);
        if (w->FUN_0079d650(&sel))
        {
            par->a13(sel.c);
            flag = 1;
        }
    }
    DAT_00b43ce0_00455060_00455060->a6(w);
    top->a23(w);
    w->a2();
    s4.fini();
    s3.fini();
    s2.fini();
    s1.fini();
    ini.FUN_0091cde3();
    return flag;
}
#pragma code_seg()
