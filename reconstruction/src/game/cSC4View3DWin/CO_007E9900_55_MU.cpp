#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern char g3_vt_007E9900[];
void F663_del3_007E9900(void* p);
struct G3Str_007E9900 { void* vt; char* buf; char p[0xc]; G3Str_007E9900(const char* s);
  __forceinline ~G3Str_007E9900() { vt = g3_vt_007E9900; if (buf) F663_del3_007E9900(buf); } };
struct G3Zs_007E9900 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Set(unsigned id, const G3Str_007E9900& s); virtual void vfn_0x10(); virtual void Reg(void* o, int k); };
struct G3Srv_007E9900 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Bind(void* a, int n); };
struct G3SP_007E9900 { G3Srv_007E9900* m; void Dtor(); };
struct G3Fac_007E9900 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned a, unsigned b, G3SP_007E9900* out); };
struct G3B1_007E9900 { char v; };
struct G3R_007E9900 { char p[0x204]; int m204; };
struct G3App_007E9900 { V16 V4 V1 virtual char Flag(); V16 V1 virtual G3R_007E9900* R(); };
struct G3If_007E9900 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void Set(int v); };
struct G3Key_007E9900 { unsigned a, b, c; };
struct G3Mgr_007E9900 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(G3Key_007E9900* k, unsigned id, G3If_007E9900** o, int a, int b); };
struct G3Com_007E9900 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(unsigned a, unsigned b, int* o); };
struct G3Cur_007E9900 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int Get(unsigned a, int b); };
struct G3Par_007E9900 { V16 V16 V4 V4 V1 virtual int H(); virtual int W(); };
struct G3Help_007E9900 { void Init(); };
struct G3Tmr_007E9900 { void Start(); };
struct G3Auto_007E9900 { void AddAll(void* o, int k); };
struct G3Outer_007E9900 { void Progress(G3B1_007E9900 b); };
G3Fac_007E9900* F663_8793ec_007E9900(); G3Com_007E9900* F663_90ddf1_007E9900();
extern G3Zs_007E9900* g3_b43cac_007E9900; extern G3App_007E9900* g3_b43c94_007E9900; extern G3Mgr_007E9900* g3_b43ca8_007E9900; extern char g3_b0dd98_007E9900[];
extern char* g3_64_007E9900; extern char* g3_70_007E9900; extern char* g3_68_007E9900; extern char* g3_6c_007E9900; extern char* g3_80_007E9900;
extern char* g3_78_007E9900; extern char* g3_7c_007E9900; extern char* g3_84_007E9900; extern char* g3_74_007E9900; extern char* g3_88_007E9900;
extern char* g3_8c_007E9900; extern char* g3_90_007E9900; extern char* g3_94_007E9900;
struct G3W_007E9900 {
  V4 V4 V1 V1 virtual G3Par_007E9900* Parent_007E9900(); V16 V16 V4 V4 V4 virtual void Move_007E9900(int a, int b, int c, int d);
  V4 V4 virtual void SetId_007E9900(unsigned id); V4 V4 V1 virtual void SetName_007E9900(const G3Str_007E9900& s);
  V4 V4 V1 V1 virtual void SetCursor(int c);
  char pad_0x4[0xd8 - 4]; char md8; char pad_0xd9[0xf4 - 0xd9]; G3Tmr_007E9900 tf4; char pad_0xf5[0x114 - 0xf5]; int m114; char p118; char m119;
  char pad_0x11a[2]; G3Auto_007E9900 a11c; char pad_0x11d[0x150 - 0x11d]; char m150; char pad_0x151[0x3d8 - 0x151]; G3Help_007E9900 h3d8;
  char InitFlag_007E9900(); char BaseInit_007E9900(); G3Cur_007E9900* Cursors_007E9900();
  char Init();
};
#pragma code_seg(".text$007E9900")
char G3W_007E9900::Init()
{
    G3Key_007E9900 key;
    if (!InitFlag_007E9900())
    {
        a11c.AddAll(((G3Outer_007E9900*)((char*)this - 0xc)) ? (char*)this - 8 : 0, 0);
        G3SP_007E9900 sp; sp.m = 0;
        G3Fac_007E9900* f = F663_8793ec_007E9900();
        if (f)
        {
            f->Get(0xeb903a32, 0xcb90253a, &sp);
        }
        sp.m->Bind(g3_b0dd98_007E9900, 0x68);
        G3Zs_007E9900* z = g3_b43cac_007E9900;
        if (z)
        {
            z->Reg(((G3Outer_007E9900*)((char*)this - 0xc)) ? this : 0, 0);
            z->Set(0x8973a69c, G3Str_007E9900(g3_64_007E9900));
            z->Set(0xca7bc5b5, G3Str_007E9900(g3_70_007E9900));
            z->Set(0xaa7a2746, G3Str_007E9900(g3_68_007E9900));
            z->Set(0x6a7a276e, G3Str_007E9900(g3_6c_007E9900));
            z->Set(0x8ab730ae, G3Str_007E9900(g3_80_007E9900));
            z->Set(0x88f3d4bb, G3Str_007E9900(g3_78_007E9900));
            z->Set(0x88f3d4bc, G3Str_007E9900(g3_7c_007E9900));
            z->Set(0x6976afa0, G3Str_007E9900(g3_84_007E9900));
            z->Set(0x4a972f37, G3Str_007E9900(g3_74_007E9900));
            z->Set(0x4a82253e, G3Str_007E9900(g3_88_007E9900));
            if (g3_b43c94_007E9900->Flag())
            {
                z->Set(0x4ac096c6, G3Str_007E9900(g3_8c_007E9900));
                z->Set(0x4ac096ca, G3Str_007E9900(g3_90_007E9900));
                z->Set(0x0bfd8064, G3Str_007E9900(g3_94_007E9900));
            }
        }
        md8 = BaseInit_007E9900();
        SetName_007E9900(G3Str_007E9900("cSC4View3DWin"));
        SetId_007E9900(0x9a47b417);
        G3Par_007E9900* a = Parent_007E9900();
        G3Par_007E9900* b = Parent_007E9900();
        Move_007E9900(0, 0, b->H(), a->W());
        SetCursor(Cursors_007E9900()->Get(0xc16c4e1b, 0));
        h3d8.Init();
        m150 = 0;
        tf4.Start();
        G3If_007E9900* itf;
        {
            key.a = 0xa2e3d533;
            key.b = 0x6a231eaa;
            key.c = 0x6a9362ef;
            itf = 0;
            if (g3_b43ca8_007E9900->Get(&key, 0x42e3ea4b, &itf, 0, 0))
            {
                if (F663_90ddf1_007E9900()->Get(0x42e967be, 0xe2c1b3c4, &m114))
                {
                    itf->Set(m114);
                }
            }
        }
        m119 = 1;
        G3B1_007E9900 bb; bb.v = 0;
        if (g3_b43c94_007E9900->R()->m204)
        {
            bb.v = 1;
        }
        ((G3Outer_007E9900*)((char*)this - 0xc))->Progress(bb);
        if (itf)
        {
            itf->Release();
        }
        sp.Dtor();
    }
    return md8;
}
#pragma code_seg()



