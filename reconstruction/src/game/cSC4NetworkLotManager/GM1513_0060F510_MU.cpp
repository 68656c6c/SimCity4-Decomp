struct cISC4Lot_F510_0060F510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool HasFlag(unsigned int); virtual bool IsType(unsigned int); virtual void SetFlag(unsigned int);
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool s19();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void SetStyle(unsigned char);
    virtual void vfn_0x70(); virtual void SetModel(unsigned int);
};
extern const unsigned int g_RoadModels_aa7758_0060F510[];
extern const unsigned char g_RoadStyles_aa7728_0060F510[];
struct cSC4NetworkLotManager_F510_0060F510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int GetA_0060F510(int x, int z); virtual int GetB(int x, int z);
    void UpdateAvenueStyle_0060F510(int x, int z);
    void UpdateRoadStyle(int x, int z, cISC4Lot_F510_0060F510 *lot);
};
#pragma code_seg(".text$0060F510")
void cSC4NetworkLotManager_F510_0060F510::UpdateRoadStyle(int x, int z, cISC4Lot_F510_0060F510 *lot)
{
    if (lot->IsType(0x40280304))
        return;
    if (!lot->s19())
        return;
    if (lot->HasFlag(0x40)) {
        UpdateAvenueStyle_0060F510(x, z);
        return;
    }
    int a = GetA_0060F510(x, z);
    int b = GetB(x, z);
    unsigned int model;
    if (lot->IsType(2) && !lot->IsType(0xd))
        model = a ? 0x8400000 : 0;
    else
        model = g_RoadModels_aa7758_0060F510[b + a * 4];
    lot->SetModel(model);
    if (model)
        lot->SetFlag(0x6000000);
    if (b > 0)
        b--;
    lot->SetStyle(g_RoadStyles_aa7728_0060F510[a * 3 + b]);
}
#pragma code_seg()


