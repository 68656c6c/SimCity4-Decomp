#include <string>
#include <vector>
#include "cRZString.h"
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
bool RZSplitString_0092B139_005C11B0(const char *s, uint32_t len, char delim, cRZString *out, uint32_t *count);   // 0x00910BD3
int SpecAtoi_005C11B0(const char *s);   // 0x0090FE93
unsigned long RZHexToULong_005C11B0(const char *s);   // 0x0090FCEF
extern "C" int atoi(const char *s);
double RZStringToDouble_005C11B0(const char *s);   // 0x00910991
struct IGfx_005C11B0 { V16 V16 V1 V1 virtual int MakeColor(int r, char g, int b); };
struct IFw_005C11B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void GetService(unsigned int a, unsigned int b, void* out); };
IFw_005C11B0* RZGetFramework();
struct GfxPtr_005C11B0 {
    IGfx_005C11B0* p;
    GfxPtr_005C11B0();
    ~GfxPtr_005C11B0();
    __forceinline IGfx_005C11B0* operator->() { return p; }
};
struct GfxPtr2_005C11B0 {
    IGfx_005C11B0* p;
    __forceinline GfxPtr2_005C11B0() {
        p = 0;
        IFw_005C11B0* f = RZGetFramework();
        if (f) f->GetService(0xc416025c, 0x73283c, &p);
    }
    ~GfxPtr2_005C11B0();
    __forceinline IGfx_005C11B0* operator->() { return p; }
};
struct IStyle_005C11B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void SetColors(int c, int bg);
    virtual void vfn_0x3c();
    virtual void SetAA(int a);
    virtual void vfn_0x44();
    virtual void SetGamma(float f);
    virtual void vfn_0x4c();
    virtual void SetSharp(float f);
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74();
    virtual void SetScale(float x, float y);
    virtual void vfn_0x7c();
    virtual void SetAdvance(float a, float b);
    virtual void vfn_0x84();
    virtual void SetSpacing(int c, int l);
};
struct IFontMgr_005C11B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual IStyle_005C11B0* Create(cRZString& name, char a, unsigned int size, unsigned int flags, int b); };
IFontMgr_005C11B0* RZ_FO_005C11B0();
void* RZ_WCM_005C11B0();
#pragma code_seg(".text$005C11B0")
IStyle_005C11B0* FUN_005c11b0_005C11B0(const cRZString* spec, unsigned int* outId)
{
    IFontMgr_005C11B0* fm = RZ_FO_005C11B0();
    if (fm != 0)
    {
        int aa = 0;
        int color = 0;
        int bg = 0;
        float gamma = 0.0f;
        float sharp = 0.0f;
        float xs = 1.0f;
        float ys = 1.0f;
        int charsp = 0;
        int linesp = 0;
        float adv = 1.0f;
        bool flag = false;
        cRZString parts[4];
        unsigned int n1 = 4;
        RZSplitString_0092B139_005C11B0(spec->data(), spec->size(), ',', parts, &n1);
        unsigned int size = SpecAtoi_005C11B0(parts[1].c_str());
        cRZString kv[12];
        unsigned int n2 = 12;
        unsigned int flags = 0;
        {
            RZSplitString_0092B139_005C11B0(parts[2].data(), parts[2].size(), '|', kv, &n2);
            for (unsigned int i = 0; i < n2; ++i)
            {
                cRZString key(kv[i]);
                cRZString val;
                int pos = key.Find("=", 0, true);
                if (pos > 0)
                {
                    val = key.Mid(pos + 1, (uint32_t)-1);
                    key = key.Left(pos);
                }
                key.MakeLower();
                val.MakeLower();
                if (key == "bold")
                {
                    flags |= 1;
                }
                else
                {
                    if (key == "italic")
                    {
                        flags |= 2;
                    }
                    else
                    {
                        if (key == "under" || key == "underline")
                        {
                            flags |= 4;
                        }
                        else
                        {
                            if (key == "strike" || key == "strikethrough")
                            {
                                flags |= 8;
                            }
                            else
                            {
                                if (key == "shadow")
                                {
                                    flags |= 0x10;
                                }
                                else
                                {
                                    if (key == "aa")
                                    {
                                        if (val == "none")
                                        {
                                            aa = 1;
                                        }
                                        else
                                        {
                                            if (val == "color")
                                            {
                                                aa = 2;
                                            }
                                            else
                                            {
                                                if (val == "bg" || val == "background")
                                                {
                                                    aa = 3;
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (key == "color" || key == "bgcolor")
                                        {
                                            cRZString cp[3];
                                            unsigned int n3 = 3;
                                            int r = 0;
                                            int g = 0;
                                            int b = 0;
                                            RZSplitString_0092B139_005C11B0(val.data(), val.size(), ',', cp, &n3);
                                            if (cp[0].Strlen() > 0)
                                            {
                                                r = atoi(cp[0].ToChar());
                                            }
                                            if (cp[1].Strlen() > 0)
                                            {
                                                g = atoi(cp[1].ToChar());
                                            }
                                            if (cp[2].Strlen() > 0)
                                            {
                                                b = atoi(cp[2].ToChar());
                                            }
                                            if (key == "color")
                                            {
                                                color = GfxPtr_005C11B0()->MakeColor(r, g, b);
                                            }
                                            else
                                            {
                                                bg = GfxPtr_005C11B0()->MakeColor(r, g, b);
                                            }
                                            flag = true;
                                        }
                                        else
                                        {
                                            if (key == "gamma")
                                            {
                                                if (val.Strlen() > 0)
                                                {
                                                    gamma = (float)RZStringToDouble_005C11B0(val.ToChar());
                                                }
                                            }
                                            else
                                            {
                                                if (key == "sharpness")
                                                {
                                                    if (val.Strlen() > 0)
                                                    {
                                                        sharp = (float)RZStringToDouble_005C11B0(val.ToChar());
                                                    }
                                                }
                                                else
                                                {
                                                    if (key == "xscale")
                                                    {
                                                        if (val.Strlen() > 0)
                                                        {
                                                            xs = (float)RZStringToDouble_005C11B0(val.ToChar());
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (key == "yscale")
                                                        {
                                                            if (val.Strlen() > 0)
                                                            {
                                                                ys = (float)RZStringToDouble_005C11B0(val.ToChar());
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (key == "linespacing")
                                                            {
                                                                if (val.Strlen() > 0)
                                                                {
                                                                    linesp = atoi(val.ToChar());
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (key == "charspacing")
                                                                {
                                                                    if (val.Strlen() > 0)
                                                                    {
                                                                        charsp = atoi(val.ToChar());
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (key == "xadvancescale")
                                                                    {
                                                                        if (val.Strlen() > 0)
                                                                        {
                                                                            adv = (float)RZStringToDouble_005C11B0(val.ToChar());
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        *outId = RZHexToULong_005C11B0(parts[3].c_str());
        IStyle_005C11B0* style;
            cRZString name(parts[0]);
            style = fm->Create(name, 0, size, flags, 1);
            if (style != 0 && RZ_WCM_005C11B0() != 0)
            {
                if (aa != 0)
                {
                    style->SetAA(aa);
                }
                if (flag)
                {
                    style->SetColors(color, bg);
                }
                else
                {
                    GfxPtr2_005C11B0 gp;
                    style->SetColors(gp->MakeColor(0, 0, 0), 0x8000000);
                }
                if (gamma != 0.0f)
                {
                    style->SetGamma(gamma);
                }
                if (sharp != 0.0f)
                {
                    style->SetSharp(sharp);
                }
                if (xs != 1.0f || ys != 1.0f)
                {
                    style->SetScale(xs, ys);
                }
                if (charsp != 0 || linesp != 0)
                {
                    style->SetSpacing(charsp, linesp);
                }
                if (adv != 1.0f)
                {
                    style->SetAdvance(adv, 1.0f);
                }
            }
        return style;
    }
    else
    {
        return 0;
    }
}
#pragma code_seg()
