#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void RZSTLFree(void *block);
struct cRZString { int vt; char *p; int a, b, c; cRZString(const char *s); __forceinline ~cRZString() { vt = 0xa80810; if (p) RZSTLFree(p); } };
struct cLotCfgMgr_004852A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Save(void *key); };
struct cISC4App_004852A0 { V16 V16 V4 V1 virtual cLotCfgMgr_004852A0 *GetCity(); };
extern cISC4App_004852A0 *DAT_00b43cec_004852A0;
extern int DAT_00b43d18_004852A0;
static char DAT_00b216b8;
struct cSC4WinLotConfigurationEditor_004852A0 {
    V64 V64 V16 V4 V4 virtual bool SaveAs_004852A0(int a, bool b, bool c); V1 virtual bool CanSave_004852A0();
    char pad_0x4[0x12c - 4]; char f12c; char pad_0x12d[0x168 - 0x12d]; int f168;
    bool VerifyObjectsAreWithinLotBounds_004852A0(bool a, bool b);
    void SetTitle_004852A0();
    int MessageBoxA_004852A0(const cRZString &s, unsigned flags);
    bool Save(bool showOk, bool showErr);
};
#pragma code_seg(".text$004852A0")
bool cSC4WinLotConfigurationEditor_004852A0::Save(bool showOk, bool showErr)
{
    bool ok = false;
    if (f168 == 0)
    {
        DAT_00b216b8 = 1;
        bool r = SaveAs_004852A0(0, showOk, showErr);
        DAT_00b216b8 = ok;
        return r;
    }
    if (VerifyObjectsAreWithinLotBounds_004852A0(true, true))
    {
        if (DAT_00b43d18_004852A0 != 0 && CanSave_004852A0())
        {
            ok = true;
            f12c = 0;
            SetTitle_004852A0();
            DAT_00b43cec_004852A0->GetCity()->Save(&f168);
            if (showOk)
            {
                MessageBoxA_004852A0(cRZString("Lot configuration saved."), 0);
            }
        }
        else
        {
            if (showErr)
            {
                MessageBoxA_004852A0(cRZString("Error saving lot configuration."), 0x10000);
            }
        }
    }
    return ok;
}
#pragma code_seg()
