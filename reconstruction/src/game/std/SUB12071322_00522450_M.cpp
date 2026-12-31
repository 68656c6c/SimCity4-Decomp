// @place 00522450 ??$sort_heap@PAUE522@@P6A_NABU1@0@Z@_STL@@YAXPAUE522@@0P6A_NABU1@1@Z@Z
#include <vector>
#include <algorithm>
void __cdecl free90(void*);
struct E14 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual ~E14(); int pad[4]; };
struct GV { E14* b; E14* e; E14* c; ~GV() { E14* p = b; E14* q = e; for (; p != q; ++p) p->~E14(); if (b) free90(b); } };
struct GI { int* b; int* e; int* c; ~GI() { if (b) free90(b); } };

struct E522 {
    int head[4];
    GV a;
    GI b;
    char tail[0x7c - 0x28];
    E522(const E522& o);
    E522& operator=(const E522& o);
};
typedef bool (*E522Cmp)(const E522& x, const E522& y);
#pragma code_seg(".text$00522450")
template void std::sort_heap<E522*, E522Cmp>(E522*, E522*, E522Cmp);
#pragma code_seg()
