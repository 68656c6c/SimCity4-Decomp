#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_00771660 { T v; W_prmw_00771660() {} W_prmw_00771660(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00771660 &operator=(T x) { v = x; return *this; } };
struct SS_00771660 {
    char* b;
    char* e;
    char* c;
    short Init(const char*, const char*, char*);
    void Append(const char*, const char*, char*);
};
struct RZ_00771660 { char* vt; SS_00771660 s; int x; };
struct SLB_00771660 {
    int w[12];
    void Init5(int, unsigned, int, int, int);
    void Init3(RZ_00771660*, int, int);
    void Dtor();
};
struct IObj_00771660 { virtual void QI_00771660(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void Use(int); };
struct Win2_00771660 { V16 V16 V4 V1 virtual char Find(unsigned, unsigned, IObj_00771660**); };
struct IMid_00771660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual Win2_00771660* W(); };
struct IWin_00771660 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual IMid_00771660* M(); };
struct IName_00771660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual const char* Str(); virtual int Len(); };
struct IN2_00771660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual IName_00771660* Name(); };
struct PB_00771660 { const char* a; const char* b; };
struct ISim_00771660 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual IN2_00771660* N();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual int Tex(); virtual char* Path(); };
struct IApp_00771660 { V16 V16 V16 V4 V4 V4 V1 virtual void Dir(RZ_00771660*); };
extern IApp_00771660* DAT_00b43c94_00771660;
extern char FUN_009afcfe_00771660(Win2_00771660*, unsigned, int, int);
extern char FUN_009afd9d_00771660(Win2_00771660*, unsigned, RZ_00771660*);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern char DAT_00a80810_00771660[];
struct SimWin_00771660 {
    char unknown_0x00[0x10];
    IWin_00771660* p10;
    char unknown_0x14[6];
    ISim_00771660* sims[11];
    unsigned idx;
    int pad4c;
    int mode;
    int flag;
    void Stat_00771660();
    void Small_00771660();
    void Large();
    void SetMySimModeWindow(int);
};
#pragma code_seg(".text$00771660")
void SimWin_00771660::SetMySimModeWindow(int)
{
    SLB_00771660 buf;
    char *c_119;
    ISim_00771660 *sim;
    Win2_00771660 *w;
    PB_00771660 *pb;
    Win2_00771660 *win;
    {
        win = p10->M()->W();
        char *pm;
        FUN_009afcfe_00771660(win, 0xea1f1e4e, 1, 0);
        IName_00771660* nm = sims[idx]->N()->Name();
        int len = nm->Len();
        const char* str = nm->Str();
        {
            int tex;
            {
                char al;
                {
                    RZ_00771660 title;
                    title.s.b = 0;
                    title.s.e = 0;
                    title.s.c = 0;
                    title.s.Init(str, str + len, &al);
                    {
                        char* vt = DAT_00a80810_00771660;
                        title.vt = vt;
                        title.x = 0;
                        FUN_009afd9d_00771660(win, 0xaa1f1e6a, &title);
                        FUN_009afd9d_00771660(win, 0xaa1f1e7b, &title);
                        FUN_009afd9d_00771660(win, 0x8a1f1efa, &title);
                        FUN_009afd9d_00771660(win, 0x8a1f1eff, &title);
                        switch (mode)
                        {
                            default:
                            {
                                {
                                    w = p10->M()->W();
                                    FUN_009afcfe_00771660(w, 0xca1f1d9c, 0, 0);
                                    FUN_009afcfe_00771660(w, 0xea1f1e4d, 0, 0);
                                    FUN_009afcfe_00771660(w, 0xaa1f1ec5, 0, 0);
                                    FUN_009afcfe_00771660(w, 0xea1f1e5e, 0, 0);
                                    FUN_009afcfe_00771660(w, 0x6a61e29f, 0, 0);
                                    FUN_009afcfe_00771660(w, 0xabbaa2d3, 0, 0);
                                }
                                break;
                            }
                            case 2:
                            Stat_00771660();
                            break;
                            case 1:
                            if (0 == flag)
                            {
                                Small_00771660();
                            }
                            else
                            {
                                Large();
                            }
                            break;
                        }
                        {
                            tex = sims[idx]->Tex();
                            IObj_00771660* o;
                            if (tex != 0)
                            {
                                buf.Init5(0, 0x46a006b0, tex, 1, 0);
                                o = 0;
                                if (win->Find(0x22220055, 0xc12cea13, (&o)))
                                {
                                    o->Use(buf.w[1]);
                                }
                                if (0 != o)
                                {
                                    o->Release();
                                }
                                buf.Dtor();
                            }
                            else
                            {
                                RZ_00771660 path;
                                path.s.b = 0;
                                path.s.e = 0;
                                path.s.c = 0;
                                char* m = (char*)RZSTLAlloc(8);
                                path.s.b = m;
                                path.s.e = m;
                                path.s.c = m + 8;
                                *m = 0;
                                path.vt = vt;
                                path.x = 0;
                                DAT_00b43c94_00771660->Dir(&path);
                                sim = sims[idx];
                                char* r = sim->Path();
                                if (r != 0)
                                {
                                    pb = (PB_00771660*)(r + 4);
                                }
                                else
                                {
                                    pb = 0;
                                }
                                path.s.Append(pb->a, pb->b, &al);
                                o = 0;
                                buf.Init3(&path, 8, 0);
                                if (o)
                                {
                                    IObj_00771660* q = o;
                                    o = 0;
                                    q->Release();
                                }
                                if (win->Find(0x22220055, 0xc12cea13, &o))
                                {
                                    o->Use(buf.w[1]);
                                }
                                buf.Dtor();
                                if (o)
                                {
                                    o->Release();
                                }
                                {
                                    pm = path.s.b;
                                    c_119 = path.vt;
                                    path.vt = vt;
                                    if (pm != 0)
                                    {
                                        RZSTLFree(pm);
                                    }
                                }
                            }
                        }
                        {
                            title.vt = vt;
                            {
                                char* tm = title.s.b;
                                if (tm != 0)
                                {
                                    RZSTLFree(tm);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()
