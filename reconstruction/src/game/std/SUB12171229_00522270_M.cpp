// @place 00522270 ??$__unguarded_partition@PAUE522@@U1@UE522Less@@@_STL@@YAPAUE522@@PAU1@0U1@UE522Less@@@Z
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
    int f0;
    float f4;
    int f8;
    unsigned int fc;
    GV a;
    GI b;
    char tail[0x7c - 0x28];
    E522(const E522& o);
    E522& operator=(const E522& o);
};
struct E522Less {
    bool operator()(const E522& x, const E522& y) const { return x.f4 < y.f4 || x.fc > y.fc; }
};
#pragma code_seg(".text$00522270")
template E522* std::__unguarded_partition<E522*, E522, E522Less>(E522*, E522*, E522, E522Less);
#pragma code_seg()
