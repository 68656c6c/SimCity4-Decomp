//@@block 00795E50
typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_00795E50 { T v; W_prmw_00795E50() {} W_prmw_00795E50(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00795E50 &operator=(T x) { v = x; return *this; } };
struct StrVec_00795E50 { char* b; char* e; char* c; int al; void FUN_004089b0(StrVec_00795E50*, int, int, char*); };
struct SV3_00795E50 { char* b; char* e; char* c; };
struct Str_00795E50 { void* vt; SV3_00795E50 v; int x; int al; };
struct Bmp_00795E50;
struct Img_00795E50 { V4 V4 virtual char Save(Str_00795E50*, Bmp_00795E50*, int); };
struct Fmt_00795E50 { V4 V4 V4 V1 virtual int Get(); };
struct Mgr_00795E50 { V16 V16 V4 V4 V1 virtual Img_00795E50* Create(); };
struct SVec_00795E50 { void FUN_004522f0(Str_00795E50*); };
extern Mgr_00795E50* DAT_00b43c94_00795E50;
extern char PTR_00a80810_00795E50;
char* FUN_0090cf54_00795E50(uint);
void FUN_0090cf63_00795E50(void*);
void FUN_0090f574_00795E50(Str_00795E50*, const char*, ...);
char FUN_00919e96_00795E50(Str_00795E50*);
char FUN_0091a1a6_00795E50(Str_00795E50*);
struct cSC4WinAnimationRecorder_00795E50 {
  char pad_u1[0x13c]; Fmt_00795E50* fmt; char pad_0x140[0x164-0x140]; SVec_00795E50 files; char pad_0x165[0x17c-0x165]; int m17c; char pad_0x180[0x1a0-0x180]; W_prmw_00795E50<int> format;
  char pad_0x1a4[0x1c0-0x1a4]; int m1c0; int count; char pad_0x1c8[0x1e4-0x1c8]; Bmp_00795E50** bmps; char pad_0x1e8[0x210-0x1e8]; int base;
  unsigned char WriteOutputBitmaps();
};
#pragma code_seg(".text$00795E50")
unsigned char cSC4WinAnimationRecorder_00795E50::WriteOutputBitmaps()
{
    int *ps_x;
    char tag;
    struct LL_00795E50_00795E50 { Str_00795E50 s; StrVec_00795E50 prefix; } L;
    Str_00795E50 &s = L.s; StrVec_00795E50 &prefix = L.prefix;
    {
        char ok = 1;
        Mgr_00795E50 * pm_DAT_00b43c94 = DAT_00b43c94_00795E50;
        if (pm_DAT_00b43c94)
        {
            {
                Img_00795E50* img = pm_DAT_00b43c94->Create();
                if (0 == img)
                {
                    return 0;
                }
                char* t = (char*)this + 0x18c;
                StrVec_00795E50* src = t ? (StrVec_00795E50*)(t + 4) : 0;
                prefix.FUN_004089b0(src, 0, -1, &tag);
                for (int i = 0; i < count && ok; i++)
                {
                    Bmp_00795E50* bmp = bmps[i];
                    if (bmp != 0)
                    {
                        s.v.b = 0;
                        (s.v).e = 0;
                        s.v.c = 0;
                        char* mem = FUN_0090cf54_00795E50(8);
                        s.v.c = mem + 8;
                        (s.v).b = mem;
                        {
                            (s.v).e = mem;
                        }
                        *mem = 0;
                        s.vt = &PTR_00a80810_00795E50;
                        ps_x = &s.x;
                        *ps_x = 0;
                        format = fmt->Get();
                        switch (format)
                        {
                            default:
                            FUN_0090f574_00795E50(&s, "%s%s %03d_%03d.jpg", m17c, prefix.b, m1c0, base + i);
                            break;
                            case 2:
                            FUN_0090f574_00795E50(&s, "%s%s %03d_%03d.png", m17c, prefix.b, m1c0, base + i);
                            break;
                            case 1:
                            FUN_0090f574_00795E50(&s, "%s%s %03d_%03d.bmp", m17c, prefix.b, m1c0, base + i);
                            break;
                        }
                        if (FUN_00919e96_00795E50(&s))
                        {
                            FUN_0091a1a6_00795E50(&s);
                        }
                        ok = img->Save(&s, bmp, 100);
                        if (ok)
                        {
                            files.FUN_004522f0(&s);
                        }
                        {
                            char* buf = s.v.b;
                            s.vt = &PTR_00a80810_00795E50;
                            {
                                char* c_254 = buf;
                                char* c_91 = c_254;
                                char* c_176 = c_91;
                                if (c_176 != 0)
                                {
                                    FUN_0090cf63_00795E50(c_254);
                                }
                            }
                        }
                    }
                    else
                    {
                        ok = 0;
                    }
                }
                base += count;
                if (prefix.b)
                {
                    FUN_0090cf63_00795E50(prefix.b);
                }
                return ok;
            }
        }
    }
    return 0;
}
#pragma code_seg()


