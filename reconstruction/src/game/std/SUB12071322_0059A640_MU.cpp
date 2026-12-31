#include <vector>
#include <string>
#include "cRZString.h"
template <class T> struct W_prmw_0059A640_0059A640 { T v; W_prmw_0059A640_0059A640() {} W_prmw_0059A640_0059A640(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0059A640_0059A640 &operator=(T x) { v = x; return *this; } };
struct Sink_a730_0059A640_0059A640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void go(char *, int, int); };
struct Obj_a730_0059A640_0059A640 { char unknown_0x00[0x90]; Sink_a730_0059A640_0059A640 *s; char pad_0x94[0x49c - 0x94]; W_prmw_0059A640_0059A640<int> x; };
int __cdecl ParseUint_0067BC70_0059A640_0059A640(void *);
void __cdecl FUN_0067a250_0059A640_0059A640(char *, const char *);
__declspec(noreturn) void __stdcall FUN_009ef84f_0059A640_0059A640(void *, void *);
int __cdecl FUN_009f0543_0059A640_0059A640(int);
extern unsigned char DAT_00b024f4_0059A640_0059A640;
template <class T> inline T *W_addr_0059A640_0059A640(T &r) { return &r; }
#pragma code_seg(".text$0059A640")
void __stdcall FUN_0059a640_0059A640_0059A640(std::vector<cRZString> *args, Obj_a730_0059A640_0059A640 *o)
{
    if (args->size() != 4)
    {
        char buf[28];
        FUN_0067a250_0059A640_0059A640(buf, "Wrong number of arguments");
        FUN_009ef84f_0059A640_0059A640(buf, &DAT_00b024f4_0059A640_0059A640);
    }
    int a = ParseUint_0067BC70_0059A640_0059A640(&(*args)[1]);
    int b = ParseUint_0067BC70_0059A640_0059A640(&(*args)[2]);
    std::string *q = &(*args)[3];
    std::string str(q->begin(), q->end());
    for (char *c = str.begin(); c != str.end(); ++c)
        *c = (char)FUN_009f0543_0059A640_0059A640(*c);
    Sink_a730_0059A640_0059A640 *s = o->s;
    if (s)
        s->go(str.begin(), a, b);
}
#pragma code_seg()
