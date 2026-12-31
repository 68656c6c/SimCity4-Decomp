#include <hash_map>
struct cISC4Lot_E2D0_0060E2D0 { virtual bool QueryInterface(unsigned int, void **); virtual unsigned int AddRef(); virtual unsigned int Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool s19();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual char s24(); virtual char s25(); };
struct Entry_E2D0_0060E2D0 { unsigned f0; cISC4Lot_E2D0_0060E2D0 *lot; void *p8; char unknown_0x0c[8]; bool b14; };
struct cSC4NetworkLotManager_E2D0_0060E2D0 {
    char unknown_0x00[0xc];
    std::hash_map<unsigned short, Entry_E2D0_0060E2D0 *> lots;
    bool Fn60cd30_0060E2D0(void *, unsigned char, int, int, int, char, char);
    void Fn60d8b0_0060E2D0(cISC4Lot_E2D0_0060E2D0 *);
    void Fn60dce0_0060E2D0(cISC4Lot_E2D0_0060E2D0 *, int, int);
    void UpdateLot(cISC4Lot_E2D0_0060E2D0 *lot, unsigned char x, int z, int a4, int a5);
};
#pragma code_seg(".text$0060E2D0")
void cSC4NetworkLotManager_E2D0_0060E2D0::UpdateLot(cISC4Lot_E2D0_0060E2D0 *lot, unsigned char x, int z, int a4, int a5)
{
    std::hash_map<unsigned short, Entry_E2D0_0060E2D0 *>::iterator it = lots.find((unsigned short)((x << 8) | z));
    if (it != lots.end()) {
        Entry_E2D0_0060E2D0 *e = (*it).second;
        if (e->b14)
            return;
        if (e->p8 && Fn60cd30_0060E2D0(e->p8, x, z, a4, a5, lot->s24(), lot->s25()))
            return;
        cISC4Lot_E2D0_0060E2D0 *o = e->lot;
        if (o) {
            o->AddRef();
            Fn60d8b0_0060E2D0(o);
            Fn60dce0_0060E2D0(o, a4, a5);
            o->Release();
        }
    } else {
        if (lot->s19())
            Fn60dce0_0060E2D0(lot, a4, a5);
    }
}
#pragma code_seg()
