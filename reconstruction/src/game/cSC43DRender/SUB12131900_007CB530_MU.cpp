#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Cam684_007CB530 { void SetTweak(float,float); };
struct Ctx684_007CB530 { char unknown_0x00[0x20]; int m20; char SetDefault(); void SetLighting(int); bool SetFog(int,float*,float,float); };
struct Fr684_007CB530 { void Build(void*,void*); };
struct Gfx684_007CB530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Clear(int); virtual void Color(float,float,float,float); virtual void Depth(double); };
struct Opts684_007CB530 { char pad_u1[0x3c]; char m3c; char pad_0x3d[0x5c - 0x3d]; char m5c; char pad_0x5d[0x2dc - 0x5d]; char m2dc; char pad_0x2dd[0x49c - 0x2dd]; char m49c; };
struct Misc684_007CB530 { char pad_u2[0x1c]; int m1c; char pad_0x20[0x44 - 0x20]; int m44; char pad_0x48[0x2ec - 0x48]; int m2ec; };
struct Cfg684_007CB530 { char unknown_0x00[0xc]; Opts684_007CB530* opts; char unknown_0x10[8]; Misc684_007CB530* misc; };
struct Q684_007CB530 { int* b; int* e; int* c; bool empty() const { return b == e; } };
struct RGBA684_007CB530 { float r, g, b, a; };
__forceinline void SetClr_007CB530(Gfx684_007CB530* g, const RGBA684_007CB530& c) { g->Color(c.r, c.g, c.b, c.a); }
struct Node684_007CB530 { Node684_007CB530* next; };
extern Gfx684_007CB530* DAT_00b4e1ec_007CB530;
extern unsigned char DAT_00b0dc19_007CB530;
extern Cfg684_007CB530* DAT_00b43cc4_007CB530;
struct R684_007CB530 {
    V16 V4 V4 virtual void Flush();
    V1 virtual void Post_007CB530();
    V4 V4 V4 V4 V1 V1 V1 V1 virtual void DrawBg_007CB530(bool);
    char Attempt(int,int);
    void ProcQueue_007CB530();
    char Restore();
    void PreS_007CB530(); void S(); unsigned PostS_007CB530();
    char Save(int,int,int,int);
    void Cleanup_007CB530();
    void ProcDirty_007CB530();
    unsigned char ClearDirty_007CB530();
    unsigned PreD_007CB530(); void D(); unsigned PostD_007CB530();
    void Shake_007CB530();
    char Draw();
    char pad_0x4[0x48 - 4];
    Cfg684_007CB530* m48;
    char pad_0x4c[0x60 - 0x4c];
    char m60, m61, p62[3], m65, p66[2];
    int m68, m6c;
    char m70[8];
    char m78[8];
    float m80, m84;
    char pad_0x88[4];
    Cam684_007CB530* m8c;
    char pad_0x90[0xe0 - 0x90];
    int me0, me4;
    char me8, me9, pea[2];
    float mec[5];
    float m100, m104;
    char m108, m109, p10a[0x114 - 0x10a];
    Fr684_007CB530* m114;
    char pad_0x118[4];
    Ctx684_007CB530* m11c;
    char pad_0x120[0x158 - 0x120];
    int m158;
    char pad_0x15c[4];
    char m160, p161[0x174 - 0x161];
    char m174, p175[0x1a0 - 0x175];
    char m1a0, p1a1[7];
    RGBA684_007CB530 m1a8; float m1b8;
    char pad_0x1bc[0x1c4 - 0x1bc];
    Q684_007CB530 q;
    char pad_0x1d0[0x1d4 - 0x1d0];
    Node684_007CB530* m1d4;
    char pad_0x1d8[0x1f8 - 0x1d8];
    int m1f8;
    char p1fc, m1fd, p1fe[0x258 - 0x1fe];
    int m258, m25c;
};
#pragma code_seg(".text$007CB530")
char R684_007CB530::Draw()
{
    if (me0 != 0 || me4 != 0)
    {
        char r = Attempt(me0, me4);
        me0 = 0;
        me4 = 0;
        if (r)
            return 1;
    }
    bool restored = false;
    if (m108)
        return 0;
    m108 = 1;
    m8c->SetTweak(m80 - (float)m258, (float)m25c + m84);
    ++m158;
    if (!q.empty())
        ProcQueue_007CB530();
    m11c->SetDefault();
    m11c->SetLighting(0);
    if (!DAT_00b0dc19_007CB530 || !m65)
    {
        m114->Build(m70, m78);
        m160 = 0;
        m174 = 0;
    }
    else if (Restore())
    {
        restored = true;
        goto flush;
    }
    if (!m1a0)
    {
        m1a0 = 1;
        SetClr_007CB530(DAT_00b4e1ec_007CB530, m1a8);
        DAT_00b4e1ec_007CB530->Depth(m1b8);
    }
    if (!m60)
    {
        bool v = DAT_00b0dc19_007CB530 && !m65;
        DrawBg_007CB530(v);
    }
flush:
    Flush();
    if (me9)
        m11c->SetFog(1, mec, m100, m104);
    if (me8)
        m11c->SetLighting(1);
    else
        m11c->SetLighting(0);
    if (!restored && m60)
    {
        bool v = DAT_00b0dc19_007CB530 && !m65;
        if (m61)
        {
            DAT_00b4e1ec_007CB530->Color(0.6f, 0.6f, 0.7f, 1.0f);
            DAT_00b4e1ec_007CB530->Clear(0x4000);
        }
        DrawBg_007CB530(v);
        Flush();
    }
    if (DAT_00b0dc19_007CB530 && !m65)
    {
        if (DAT_00b43cc4_007CB530->opts->m5c)
        {
            PreS_007CB530();
            PostS_007CB530();
            S();
        }
        restored = true;
        m65 = Save(0, 0, m68, m6c);
    }
    if (restored)
    {
        if (m1fd && m48->opts->m49c)
            Cleanup_007CB530();
        if (m1d4->next != m1d4)
        {
            int a = m1f8;
            int d = m48->misc->m2ec + a;
            if (m158 > d || m158 < a)
                ProcDirty_007CB530();
        }
    }
    else if (m1d4->next != m1d4)
    {
        ClearDirty_007CB530();
    }
    m109 = 0;
    Flush();
    if (!restored && DAT_00b43cc4_007CB530->opts->m5c)
    {
        PreS_007CB530();
        PostS_007CB530();
        S();
    }
    if (DAT_00b43cc4_007CB530->opts->m3c)
    {
        PreD_007CB530();
        D();
        PostD_007CB530();
    }
    m11c->SetLighting(0);
    m11c->SetFog(0, 0, 3.4028235e38f, 3.4028235e38f);
    Post_007CB530();
    if (!m48->opts->m2dc)
    {
        m258 = 0;
        m25c = 0;
    }
    else
    {
        Shake_007CB530();
        m258 += m48->misc->m44;
        m25c += m48->misc->m1c;
    }
    m8c->SetTweak(m80 - (float)m258, (float)m25c + m84);
    m11c->m20 = 0;
    m108 = 0;
    return 1;
}
#pragma code_seg()
