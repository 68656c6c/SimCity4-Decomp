#include <vector>
typedef std::vector<std::vector<unsigned char> > GridA_0068C750_0068C750;
typedef std::vector<std::vector<unsigned char> > GridB_0068C750_0068C750;
struct OccC550_0068C750_0068C750 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual int GetType_0068C750_0068C750(); };
struct MgrC550_0068C750_0068C750 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual OccC550_0068C750_0068C750* Get(int, int, int); };
struct MapA_0068C750_0068C750 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int W(); virtual int H();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual GridA_0068C750_0068C750* Grid(); };
struct MapB_0068C750_0068C750 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int Shift(); virtual int W(); virtual int H();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual GridB_0068C750_0068C750* Grid(); };
extern MgrC550_0068C750_0068C750* DAT_00b43d08_0068C750_0068C750;
typedef void (__cdecl *CbC550)(unsigned char*, unsigned char, void*);
#pragma code_seg(".text$0068C750")
#define BODY_0068C750_0068C750(v) OccC550_0068C750_0068C750* o = m->Get(x, z, 0); if (o) { int t = o->GetType_0068C750_0068C750(); if (t == 1 || t == 2 || t == 3) cb(&(*ga)[x][z], v, ctx); }
void FUN_0068c550_0068C750_0068C750(MapA_0068C750_0068C750* a, MapB_0068C750_0068C750* b, CbC550 cb, void* ctx)
{
    MgrC550_0068C750_0068C750* m = DAT_00b43d08_0068C750_0068C750;
    int w = a->W();
    int h = a->H();
    GridA_0068C750_0068C750* ga = a->Grid();
    int shift = b->Shift();
    int bw = b->W();
    int bh = b->H();
    GridB_0068C750_0068C750* gb = b->Grid();
    if (shift == 0) {
        for (int x = 0; x < w; x++)
            for (int z = 0; z < h; z++) {
                BODY_0068C750_0068C750((*gb)[x][z])
            }
    } else {
        for (int i = 0; i < bw; i++)
            for (int j = 0; j < bh; j++) {
                unsigned char v = (*gb)[i][j];
                int x0 = i << shift, x1 = (i + 1) << shift, z0 = j << shift, z1 = (j + 1) << shift;
                for (int x = x0; x < x1; x++)
                    for (int z = z0; z < z1; z++) { BODY_0068C750_0068C750(v) }
            }
    }
}
#pragma code_seg()
