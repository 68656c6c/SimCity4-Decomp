#include <string.h>
#include <string>
#include <vector>
#include "cRZString.h"
typedef unsigned int uint32_t;
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
extern "C" unsigned long __cdecl strtoul(const char*, char**, int);
void __cdecl operator delete(void*);
struct A1Tgt_0051CBF0 { char unknown_0x00[0x60]; std::vector<unsigned long> ids; };
struct A1Lua_0051CBF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Pop(int); };
bool __cdecl A1GetField_0051CBF0(A1Lua_0051CBF0*, const char*, int);
bool __cdecl A1ReadTable_0051CBF0(A1Lua_0051CBF0*, std::vector<cRZString>*, int);
struct A1Sys_0051CBF0 { char unknown_0x00[0x18]; A1Lua_0051CBF0* L; bool ImportSFXList(int key, A1Tgt_0051CBF0* t); };
#pragma code_seg(".text$0051CBF0")
bool A1Sys_0051CBF0::ImportSFXList(int key, A1Tgt_0051CBF0* t)
{
    A1Lua_0051CBF0* l = L;
    if (A1GetField_0051CBF0(l, "sfx", key))
    {
        std::vector<cRZString> v;
        A1ReadTable_0051CBF0(L, &v, -1);
        t->ids.clear();
        for (std::vector<cRZString>::iterator p = v.begin(); p != v.end(); ++p)
            t->ids.push_back(strtoul(p->ToChar(), 0, 16));
        L->Pop(1);
    }
    return true;
}
#pragma code_seg()


