#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))
#include <new>
#define VF(t, o) (*(volatile t *)((char *)this + (o)))

struct SAp_0066AA00 : std::string { void FUN_0040ebc0(const char*, const char*, void*); };
void FUN_0066e3e0_0066AA00(int, cRZString*);
void FUN_00674140_0066AA00(int, int, cRZString*);
struct Prop_0066AA00 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int vC(); virtual void vfn_0x10(); virtual int v14(); };
struct List_0066AA00 { V16 V16 V16 V4 V1 V1 V1 virtual void vDC(int*, int*);
  V16 V16 V16 V4 V4 virtual void v1C0(int, int, char*, int, int, int);
  V4 V1 V1 virtual void v1DC(int, int, int); };
#pragma code_seg(".text$0066AA00")
void __stdcall addPropertyToListBox_0066AA00(List_0066AA00* list, Prop_0066AA00* prop, char a, char b)
{
    int id = prop->vC();
    int val = prop->v14();
    cRZString s[2];
    FUN_0066e3e0_0066AA00(id, &s[0]);
    if (a != 0 && b == 0)
    {
        ((SAp_0066AA00 *)(std::string *)&s[0])->FUN_0040ebc0(" (C)", " (C)" + 4, &a);
    }
    FUN_00674140_0066AA00(id, val, &s[1]);
    list->v1C0(0, 0x7fffffff, (char *)s[0].data(), s[0].size(), 1, 0);
    list->v1C0(1, 0x7fffffff, (char *)s[1].data(), s[1].size(), 1, 0);
    int x, y;
    list->vDC(&y, &x);
    list->v1DC(0, x, x);
}
#pragma code_seg()
