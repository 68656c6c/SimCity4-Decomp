#include "cS3DVector3.h"

typedef unsigned long u32_005E3070;
struct Rect833f_005E3070 { int x0, z0, x1, z1; };
struct ILot833f_005E3070 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual u32_005E3070 GetFlags();     // slot 12
    virtual void SetFlags(u32_005E3070 f);        // slot 13
    virtual void GetRect(Rect833f_005E3070 *r);   // slot 14
    virtual void vfn_0x3c(); virtual float GetH();             // slot 16
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void GetCell(int *x, int *z);   // slot 21
};
struct IUnk833f_005E3070 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct IBox833f_005E3070 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Commit();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetPos(cS3DVector3 *p); };
struct Occ833f_005E3070 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void *Get(int i);
    virtual void SetSize(cS3DVector3 *s); virtual void vfn_0x14(); virtual void SetLot(ILot833f_005E3070 *l);
    virtual void vfn_0x1c(); virtual void SetEdges(u32_005E3070 m); virtual void vfn_0x24(); virtual void SetEdgeArr(int *e); virtual void vfn_0x2c(); virtual void SetType(u32_005E3070 t);
    IBox833f_005E3070 box;
    Occ833f_005E3070 *Init();   // 0x005E2F40
};
struct ILM833f_005E3070 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Add(void *o);                       // slot 20
    virtual void Remove(IUnk833f_005E3070 *o, int a, int b);         // slot 21
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual bool Find(IUnk833f_005E3070 **o, int x, int z, u32_005E3070 id);   // slot 33
};
struct IWT833f_005E3070 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual bool Check(Occ833f_005E3070 *o, u32_005E3070 t); };   // slot 29
extern ILM833f_005E3070 *gLM833f_005E3070;   // 0x00B43D0C
extern IWT833f_005E3070 *gWT833f_005E3070;   // 0x00B43D68
bool __cdecl GetLotWallEdgeFlags833f_005E3070(ILot833f_005E3070 *l, float h, Rect833f_005E3070 *r, int *e, float *top);   // 0x005E2CE0
void *__cdecl OccAlloc833f_005E3070(u32_005E3070 n);   // 0x005E2A50
u32_005E3070 __cdecl GetRetainingWallType833f_005E3070(ILot833f_005E3070 *l);   // 0x005E2ED0
#pragma code_seg(".text$005E3070")
bool __cdecl AddRetainingWallOccupant833f_005E3070(ILot833f_005E3070 *lot, bool add)
{
    bool removed = false;
    if (add)
    {
        if (lot->GetFlags() & 1)
        {
            Rect833f_005E3070 rect;
            lot->GetRect(&rect);
            float top = 0;
            float height = lot->GetH();
            int edges[4];
            if (GetLotWallEdgeFlags833f_005E3070(lot, height, &rect, edges, &top))
            {
                ILM833f_005E3070 *lotManager = gLM833f_005E3070;
                void *memory = OccAlloc833f_005E3070(0x6c);
                Occ833f_005E3070 *wall = memory ? ((Occ833f_005E3070 *)memory)->Init() : 0;
                wall->AddRef();
                u32_005E3070 type = GetRetainingWallType833f_005E3070(lot);
                IWT833f_005E3070 *textures = gWT833f_005E3070;
                if (type == 0 || textures->Check(wall, type))
                {
                    struct { u32_005E3070 edge0, edge1, edge2, edge3; } used = { edges[0] != 0, edges[1] != 0, edges[2] != 0, edges[3] != 0 };
                    wall->SetEdges(((used.edge3 << 1 | used.edge2) << 1 | used.edge1) << 1 | used.edge0);
                    cS3DVector3 pos, size;
                    pos.x = (float)((rect.x0 + rect.x1 + 1) * 16) * 0.5f;
                    pos.y = height;
                    pos.z = (float)((rect.z1 + rect.z0 + 1) * 16) * 0.5f;
                    size.x = (float)((rect.x1 - rect.x0 + 1) * 16);
                    size.y = top - height;
                    size.z = (float)((rect.z1 - rect.z0 + 1) * 16);
                    wall->box.SetPos(&pos);
                    wall->SetSize(&size);
                    wall->SetLot(lot);
                    wall->SetEdgeArr(edges);
                    wall->SetType(type);
                    wall->box.Commit();
                    lotManager->Add(wall->Get(0));
                    u32_005E3070 flags = lot->GetFlags() | 4;
                    lot->SetFlags(flags);
                }
                wall->Release();
            }
        }
    }
    else
    {
        ILM833f_005E3070 *lotManager = gLM833f_005E3070;
        IUnk833f_005E3070 *occupant;
        int cellX, cellZ;
        occupant = 0;
        lot->GetCell(&cellX, &cellZ);
        if (lotManager->Find(&occupant, cellX, cellZ, 0x895d1169) && occupant)
        {
            lotManager->Remove(occupant, 1, 0);
            occupant->Release();
            removed = true;
        }
        u32_005E3070 flags = lot->GetFlags() & ~4u;
        lot->SetFlags(flags);
    }
    return removed;
}
#pragma code_seg()
