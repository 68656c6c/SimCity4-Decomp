#include "cS3DVector3.h"
#include "SC4MessageIDs.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct U6BC { virtual char QI(unsigned, void *); virtual void AddRef(); virtual void Release(); };
struct Occ6BC : U6BC {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void SetPos(cS3DVector3 *);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual void Msg(unsigned, int); };
struct Obj6BC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3 *); };
struct Lot6BC : U6BC { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual Obj6BC *GetObj(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual char Flag(); };
struct Mgr6BC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Upd(Occ6BC *, int);
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual char Get(Occ6BC **, int, int, unsigned); };
struct Ter6BC {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual float H(float, float);
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual float Top(); };
struct Bits6BC {
    int x0, z0, p8, pc, p10; unsigned w, h; int p1c; unsigned **rows;
    __forceinline bool Get(int x, int z) {
        unsigned dx = x - x0; unsigned dz = z - z0;
        if (dx < w && dz < h) return (rows[dx][dz >> 5] & (1 << (dz & 0x1f))) != 0;
        return false;
    }
};
extern char DAT_00b0d2b8;
__forceinline const float &mn6BC(const float &a, const float &b) { return a < b ? b : a; }
struct Zone6BC {
    char unknown_0x00[0xc]; Bits6BC *bits; char pad_0x10[0x60 - 0x10]; Ter6BC *ter; int p64; Mgr6BC *mgr;
    void DezoneCell_006bcaa0(int, int, int, int);
    void HandleCellTerrainChange(int x, int z);
};
#pragma code_seg(".text$006BCBC0")
void Zone6BC::HandleCellTerrainChange(int x, int z)
{
    Lot6BC *lot = 0;
    Occ6BC *occ = 0;
    if (bits->Get(x, z)) {
        if (mgr->Get(&occ, x, z, 0x6a11bd2b)) {
            if (lot) { Lot6BC *t = lot; lot = 0; t->Release(); }
            if (occ->QI(0x2a15f262, &lot)) {
                cS3DVector3 pos;
                lot->GetObj()->GetPos(&pos);
                float h = ter->H(pos.x, pos.z);
                float d = pos.y - h;
                float top = ter->Top();
                if ((float)fabs(d) >= 0.25f) {
                    if (lot->Flag()) {
                        DezoneCell_006bcaa0(x, z, 1, 1);
                    } else if (DAT_00b0d2b8) {
                        pos.y = mn6BC(top, h);
                        occ->SetPos(&pos);
                        mgr->Upd(occ, 1);
                        occ->Msg(kSC4MessageChangeOccupant, 0);
                    }
                }
                if (lot) { Lot6BC *t = lot; lot = 0; t->Release(); }
            }
            occ->Release();
        } else {
            DezoneCell_006bcaa0(x, z, 1, 1);
        }
        if (lot) lot->Release();
    }
}
#pragma code_seg()









