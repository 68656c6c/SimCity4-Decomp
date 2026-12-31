#include <vector>
#include <string>
#include "cRZString.h"
template <class T> struct W_prmw_0059A730 { T v; W_prmw_0059A730() {} W_prmw_0059A730(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0059A730 &operator=(T x) { v = x; return *this; } };
struct Sink_a730_0059A730 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void go(char *, int, int); };
struct Obj_a730_0059A730 { char unknown_0x00[0x90]; Sink_a730_0059A730 *s; char pad_0x94[0x49c - 0x94]; W_prmw_0059A730<int> x; };
int __cdecl ParseUint_0067BC70_0059A730(void *);
void __cdecl FUN_0067a250_0059A730(char *, const char *);
__declspec(noreturn) void __stdcall FUN_009ef84f_0059A730(void *, void *);
int __cdecl FUN_009f0543_0059A730(int);
extern unsigned char DAT_00b024f4_0059A730;
template <class T> inline T *W_addr_0059A730(T &r) { return &r; }
#pragma code_seg(".text$0059A730")
void __stdcall FUN_0059a730_0059A730(std::vector<cRZString> *args, Obj_a730_0059A730 *o)
{
    if (args->size() != 3)
    {
        char buf[28];
        FUN_0067a250_0059A730(buf, "Wrong number of arguments");
        FUN_009ef84f_0059A730(buf, &DAT_00b024f4_0059A730);
    }
    int a = ParseUint_0067BC70_0059A730(&(*args)[1]);
    std::string *q = &(*args)[2];
    std::string str(q->begin(), q->end());
    for (char *c = str.begin(); c != str.end(); ++c)
        *c = (char)FUN_009f0543_0059A730(*c);
    if (o->s)
        o->s->go(str.begin(), o->x, a);
}
#pragma code_seg()
