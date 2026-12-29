//@@block 005B7C90
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define F_005B7C90(T,o) (*(T*)((char*)this + (o)))
extern "C" double fabs(double);
#pragma intrinsic(fabs)
extern long DAT_00a80810_005B7C90;
extern float DAT_00b22d70_005B7C90;
extern int DAT_00b0a668_005B7C90;
extern int DAT_00b0a66c_005B7C90;
extern long DAT_00b0a670_005B7C90;
char* FUN_0090cf54_005B7C90(unsigned n);
void FUN_0090cf63_005B7C90(void* p);
struct Std_005B7C90 { char* b; char* e; char* c; };
struct Str_005B7C90 { V4 V1 virtual int f14(); };
struct RZS_005B7C90 {
    void* vt; Std_005B7C90 s; unsigned x;
    __forceinline void init() {
        s.b = 0; s.e = 0; s.c = 0;
        char* p = FUN_0090cf54_005B7C90(8);
        s.b = p; s.e = p; s.c = p + 8;
        *p = 0;
        vt = &DAT_00a80810_005B7C90;
        x = 0;
    }
    __forceinline void kill() {
        char* p = s.b;
        vt = &DAT_00a80810_005B7C90;
        if (p) FUN_0090cf63_005B7C90(p);
    }
};
extern Str_005B7C90* (*DAT_00a8087c_005B7C90)(RZS_005B7C90* s, const char* f, ...);
struct Tex_005B7C90 { V4 V1 virtual char f14(int h); };
extern Tex_005B7C90* DAT_00b43d1c_005B7C90;
struct Desc_005B7C90 { void FUN_005af940(); void FUN_005b1c80(); };
struct Emit_005B7C90 { V16 V4 V4 V4 V1 virtual float f74(); };
__forceinline const float& fmaxr_005B7C90(const float& a, const float& b) { return a < b ? b : a; }
__forceinline float fabsf970_005B7C90(float x) { return (float)fabs(x); }
__forceinline bool farf_005B7C90(const float& a, float g) { return !(fabsf970_005B7C90(a - g) < 0.0001f); }
struct cSC4ParticlesEffect_005B7C90 {
    V16 virtual void f40(void* p);
    void FUN_005b2260_005B7C90(int m);
    bool FUN_005b74c0_005B7C90(int t);
    void FUN_005b7030_005B7C90(int v);
    void SetDescription(char* nd);
};
struct Z9_005B7C90 { int m[9]; __forceinline void Zero() { m[0]=0; m[1]=0; m[2]=0; m[3]=0; m[4]=0; m[5]=0; m[6]=0; m[7]=0; m[8]=0; } };
struct V3i_005B7C90 { int x, y, z; __forceinline void Zero() { x = 0; y = 0; z = 0; } __forceinline void Set(const V3i_005B7C90& o) { x = o.x; y = o.y; z = o.z; } };
struct Box_005B7C90 { V3i_005B7C90 a, b; __forceinline void Set(const Box_005B7C90& o) { b.Set(o.b); a.Set(o.a); } };
#pragma code_seg(".text$005B7C90")
void cSC4ParticlesEffect_005B7C90::SetDescription(char* nd)
{
    int a_3;
    char* old = F_005B7C90(char*, 0x24);
    char *c_58;
    char *c_28;
    if (!(nd == old))
    {
        if (nd)
        {
            ((Desc_005B7C90*)nd)->FUN_005af940();
        }
        char* c_244 = nd;
        F_005B7C90(char*, 0x24) = c_244;
        if (old)
        {
            char* c_47 = old;
            ((Desc_005B7C90*)c_47)->FUN_005b1c80();
        }
    }
    F_005B7C90(char, 0x21a) = 0;
    FUN_005b2260_005B7C90(*(unsigned char*)(F_005B7C90(char*, 0x24) + 0xd4));
    FUN_005b74c0_005B7C90(*(int*)(F_005B7C90(char*, 0x24) + 0xd0));
    f40((char*)this + 0x28);
    {
        const float* lp = &fmaxr_005B7C90((1e-06f), *(float*)(F_005B7C90(char*, 0x24) + 0x14));
        F_005B7C90(double, 0x130) = 1.0 / *lp;
        F_005B7C90(int, 0x88) = -1;
    }
    F_005B7C90(float, 0x1cc) = 1.0;
    F_005B7C90(float, 0x1d0) = 1.0f;
    F_005B7C90(float, 0x1e0) = 1.0;
    F_005B7C90(float, 0x1e4) = 1.0;
    F_005B7C90(int, 0x1d4) = DAT_00b0a668_005B7C90;
    F_005B7C90(int, 0x1d8) = DAT_00b0a66c_005B7C90;
    F_005B7C90(int, 0x1dc) = DAT_00b0a670_005B7C90;
    F_005B7C90(Z9_005B7C90, 0x194).Zero();
    F_005B7C90(Box_005B7C90, 0x200).Set(*(Box_005B7C90*)(F_005B7C90(char*, 0x24) + 0x50));
    F_005B7C90(V3i_005B7C90, 0xfc).Zero();
    {
        unsigned fl = **(unsigned* *)((char*)this + 0x24);
        if ((unsigned char)(fl >> 12) & 1)
        {
            if (((!((unsigned char)(fl >> 14) & 1))))
            {
                if (((!((unsigned char)(fl >> 15) & 1))))
                {
                    float h = F_005B7C90(Emit_005B7C90*, 0x1f0)->f74();
                    F_005B7C90(float, 0x204) += h;
                    F_005B7C90(float, 0x210) += h;
                }
            }
            if ((unsigned char)(**(unsigned**)((char*)this + 0x24) >> 13) & 1)
            {
                FUN_005b7030_005B7C90(0);
            }
            else
            {
                Box_005B7C90& bx = F_005B7C90(Box_005B7C90, 0x200);
                bx.a.x = 0;
                bx.b.x = F_005B7C90(int, 0x1f4);
                bx.a.z = 0;
                bx.b.z = F_005B7C90(int, 0x1f8);
            }
        }
    }
    {
        char* d = F_005B7C90(char*, 0x24);
        float g;
        g = DAT_00b22d70_005B7C90;
        {
            const float a_144 = *(float*)(d + 0x18c);
            {
                F_005B7C90(bool, 0x15c) = farf_005B7C90(a_144, g) || farf_005B7C90(*(float*)(d + 0x190), g) || farf_005B7C90(*(float*)(d + 0x194), g);
                bool r = F_005B7C90(bool, 0x15c);
                if (r)
                {
                    F_005B7C90(V3i_005B7C90, 0x160).Set(*(V3i_005B7C90*)(d + 0x18c));
                }
            }
        }
    }
    Tex_005B7C90* c_128 = DAT_00b43d1c_005B7C90;
    {
        Tex_005B7C90* tex = c_128;
        RZS_005B7C90 s;
        if ((unsigned char)(**(unsigned* *)((char*)this + 0x24) >> 8) & 1)
        {
            s.init();
            int a_89 = *(int*)(F_005B7C90(char*, 0x24) + 0x160);
            F_005B7C90(char, 0x218) = tex->f14(DAT_00a8087c_005B7C90(&s, "%s_terrain", a_89)->f14());
            s.kill();
            s.init();
            {
                a_3 = *(int*)(F_005B7C90(char*, 0x24) + 0x160);
                F_005B7C90(char, 0x219) = tex->f14(DAT_00a8087c_005B7C90(&s, "%s_water", a_3)->f14());
            }
            s.kill();
        }
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
