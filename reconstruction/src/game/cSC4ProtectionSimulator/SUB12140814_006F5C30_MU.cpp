#include <list>
struct Grid_6F5C30_006F5C30;
void FUN_005e4500_6F5C30_006F5C30(Grid_6F5C30_006F5C30 *g, int w, int h, int cx, int cz, float rad, float peak, float edge);
void *G20NewArray_6F5C30_006F5C30(unsigned n);
void G84L_DelArr_6F5C30_006F5C30(void *p);
struct SimGrid_6F5C30_006F5C30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int GetWidth(); virtual int GetHeight(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual float GetCellSize();
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
        virtual Grid_6F5C30_006F5C30 *GetData(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void Fill(int);
};
struct ProtInfo_6F5C30_006F5C30 { float x; float z; float radius; int peak; int edge; int pad; };
struct LotRec_6F5C30_006F5C30 { char unknown_0x00[0x10]; bool valid; float x; float y; float z; unsigned type; char unknown_0x24[8]; };
struct LotMgr_6F5C30_006F5C30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool GetLot(unsigned id, LotRec_6F5C30_006F5C30 *rec);
    virtual unsigned GetCount(unsigned kind);
    virtual void GetLots(unsigned kind, unsigned *out, unsigned *count);
};
extern LotMgr_6F5C30_006F5C30 *g_lotMgr_b43d04_6F5C30_006F5C30;
template <class T> struct TmpArray_6F5C30_006F5C30 {
    unsigned cap_006F5C30;
    T *heap;
    T buf[64];
    __forceinline TmpArray_6F5C30_006F5C30() : cap_006F5C30(0xffffffff), heap(0) {}
    __forceinline T *Get(unsigned n) {
        if (cap_006F5C30 == 0xffffffff) {
            cap_006F5C30 = n;
            if (n < 64)
                return buf;
            heap = (T *)G20NewArray_6F5C30_006F5C30(n * sizeof(T));
            return heap;
        }
        return (T *)G20NewArray_6F5C30_006F5C30(n * sizeof(T));
    }
    __forceinline ~TmpArray_6F5C30_006F5C30() {
        if (cap_006F5C30 != 0xffffffff && heap)
            G84L_DelArr_6F5C30_006F5C30(heap);
    }
};
class cSC4ProtectionSimulator_6F5C30_006F5C30 {
public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void GetInfoForType_006F5C30(unsigned type, ProtInfo_6F5C30_006F5C30 *info);
    virtual unsigned GetLotKind_006F5C30();
    virtual void GetInfoForBuilding_006F5C30(void *b, ProtInfo_6F5C30_006F5C30 *info);
    char unknown_0x04[0x78];
    SimGrid_6F5C30_006F5C30 *grid;
    std::list<void *> buildings;
    void UpdateUnadjustedProtectionGrid();
};
#pragma code_seg(".text$006F5C30")
void cSC4ProtectionSimulator_6F5C30_006F5C30::UpdateUnadjustedProtectionGrid()
{
    float scale = grid->GetCellSize();
    int w = grid->GetWidth();
    int h = grid->GetHeight();
    grid->Fill(0);
    Grid_6F5C30_006F5C30 *data = grid->GetData();
    ProtInfo_6F5C30_006F5C30 info;
    for (std::list<void *>::iterator it = buildings.begin(); it != buildings.end(); ++it) {
        GetInfoForBuilding_006F5C30(*it, &info);
        FUN_005e4500_6F5C30_006F5C30(data, w, h, (int)(info.x * scale), (int)(info.z * scale), info.radius * scale, (float)info.peak, (float)info.edge);
    }
    LotMgr_6F5C30_006F5C30 *mgr = g_lotMgr_b43d04_6F5C30_006F5C30;
    if (mgr) {
        TmpArray_6F5C30_006F5C30<unsigned> arr;
        unsigned kind = GetLotKind_006F5C30();
        unsigned count = mgr->GetCount(kind);
        unsigned *ids = arr.Get(count);
        if (count > 0) {
            mgr->GetLots(kind, ids, &count);
            for (unsigned i = 0; i < count; i++) {
                LotRec_6F5C30_006F5C30 rec;
                if (mgr->GetLot(ids[i], &rec) && rec.valid) {
                    GetInfoForType_006F5C30(rec.type, &info);
                    FUN_005e4500_6F5C30_006F5C30(data, w, h, (int)(rec.x * scale), (int)(rec.z * scale), info.radius * scale, (float)info.peak, (float)info.edge);
                }
            }
        }
    }
}
#pragma code_seg()
