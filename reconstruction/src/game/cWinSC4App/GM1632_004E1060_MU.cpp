template <class T> struct W_prmw_004E1060 { T v; W_prmw_004E1060() {} W_prmw_004E1060(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004E1060 &operator=(T x) { v = x; return *this; } };
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern void* g_vt_a80810_004E1060;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
char __cdecl FUN_00418a40_004E1060(void*, const char*);
struct Str_004E1060 {
    void* vt; char* b; char* e; char* c; W_prmw_004E1060<int> rc;
    Str_004E1060* ctor(const char*);
    void MakeLower();
    __forceinline void init() { b = 0; e = 0; c = 0; char* p = (char*)RZSTLAlloc(8); c = p + 8; b = p; e = p; *p = 0; vt = &g_vt_a80810_004E1060; rc = 0; }
    __forceinline void dtor() { vt = &g_vt_a80810_004E1060; if (b) RZSTLFree(b); }
};
struct Win { V16 V16 V4 V4 V1 virtual int w(); virtual int h(); };
struct Key { int a, b, c; };
struct Ptr_004E1060 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void rel(); virtual void s3(int); };
struct Reg_004E1060 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char s3(Key*, int, Ptr_004E1060**, int, int); };
struct Com_004E1060 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char s3(int, int, void*); };
struct Ini_004E1060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual char s8(Str_004E1060*, Str_004E1060*, int); };
struct IniSvc_004E1060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual Ini_004E1060* s21(); };
struct Bus_004E1060 { virtual void s0(int, void*); virtual void s1(); };
struct S5_004E1060 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(void*, int); };
struct Msg_004E1060 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void s3(int, Str_004E1060*); virtual void vfn_0x10(); virtual void s5(void*, int); };
struct Cfg_004E1060 { char p[0x4ee]; char f; };
struct Tmr_004E1060 { void Start(); };
extern Reg_004E1060* g_b43ca8_004E1060;
extern Bus_004E1060* g_b43c9c_004E1060;
extern S5_004E1060* g_b43ccc_004E1060;
extern Msg_004E1060* g_b43cac_004E1060;
extern Cfg_004E1060* g_b43cd8_004E1060;
extern const char* g_b097f0_004E1060;
Com_004E1060* FUN_0090ddf1_004E1060();
IniSvc_004E1060* FUN_008793ec_004E1060();
void DoModelessWin_0078C590_004E1060();
struct App_004E1060 {
    V4 V4 V1 V1 virtual Win* s10_004E1060(); V16 V16 V4 V4 V4 virtual void s55_004E1060(int, int, int, int);
    V4 V4 virtual void s64_004E1060(int); V1 V1 V1 virtual void s68_004E1060(int, int); V4 V1 virtual void s74_004E1060(Str_004E1060*);
    char pad_u1[0xd4]; int d8; char pad_0xdc[8]; Bus_004E1060* e4; int e8; char pad_0xec[0xc]; int f8; int pfc; Tmr_004E1060 t100;
    char get_init_flag_004E1060(); void GZInit_004E1060(); char Intro_004E1060(); char Splash_004E1060(); char Init();
};
#pragma code_seg(".text$004E1060")
char App_004E1060::Init()
{
    if (get_init_flag_004E1060())
    {
        return 1;
    }
    GZInit_004E1060();
    {
        Str_004E1060 t;
        s74_004E1060(t.ctor("WinSC4App"));
        t.dtor();
    }
    s64_004E1060(0x6104489a);
    s68_004E1060(0x800, 0);
    Win* a = s10_004E1060();
    Win* b = s10_004E1060();
    s55_004E1060(0, 0, b->w(), a->h());
    Ptr_004E1060* ptr;
    Key k;
    k.a = 0xa2e3d533;
    k.b = 0x6a231eaa;
    k.c = 0x6a9362f1;
    ptr = 0;
    if ((g_b43ca8_004E1060->s3(&k, 0x42e3ea4b, &ptr, 0, 0)) && (FUN_0090ddf1_004E1060()->s3(0x42e967be, 0xe2c1b3c4, &f8)))
    {
        ptr->s3(f8);
    }
    t100.Start();
    Ini_004E1060* ini = FUN_008793ec_004E1060()->s21();
    Str_004E1060 s;
    s.init();
    char r;
    {
        Str_004E1060 t;
        r = ini->s8(t.ctor("intro"), &s, 1);
        t.dtor();
    }
    if (!r)
        goto intro;
    s.MakeLower();
    if (!FUN_00418a40_004E1060(&s.b, "off"))
    {
intro:
        Intro_004E1060();
    }
    else
        Splash_004E1060();
    ;
    e4 = g_b43c9c_004E1060;
    e4->s1();
    e4->s0(0xc47b747c, &e8);
    S5_004E1060* c = g_b43ccc_004E1060;
    if (c)
    {
        c->s5(&d8, 0x2a9496c9);
    }
    Msg_004E1060* m = g_b43cac_004E1060;
    if (m)
    {
        m->s5(this, 0);
        {
            Str_004E1060 t;
            m->s3(0xea5edb88, t.ctor(g_b097f0_004E1060));
            t.dtor();
        }
    }
    if (g_b43cd8_004E1060->f)
    {
        DoModelessWin_0078C590_004E1060();
    }
    s.dtor();
    if (ptr)
    {
        ptr->rel();
    }
    return 1;
}
#pragma code_seg()


