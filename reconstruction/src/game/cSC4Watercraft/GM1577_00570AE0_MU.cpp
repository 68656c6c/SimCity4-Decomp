//@@block 00570AE0
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
struct TrafSim_00570AE0 { char pad_0xad[0xa9c]; int a9c; char pad_0xaa0[0xac4 - 0xaa0]; int ac4; };
struct ICity_00570AE0 { virtual void v00_00570AE0(); virtual void v04_00570AE0(); virtual void v08_00570AE0(); virtual void v0c_00570AE0(); virtual void v10_00570AE0(); virtual void v14_00570AE0(); virtual void v18_00570AE0(); virtual void v1c_00570AE0(); virtual void v20_00570AE0(); virtual void v24_00570AE0(); virtual void v28_00570AE0(); virtual void v2c_00570AE0(); virtual void v30_00570AE0(); virtual void v34_00570AE0(); virtual void v38_00570AE0(); virtual void v3c_00570AE0(); virtual void v40_00570AE0(); virtual void v44_00570AE0(); virtual void v48_00570AE0(); virtual void v4c_00570AE0(); virtual void v50_00570AE0(); virtual void v54_00570AE0(); virtual void v58_00570AE0(); virtual void v5c_00570AE0(); virtual void v60_00570AE0(); virtual void v64_00570AE0(); virtual void v68_00570AE0(); virtual void v6c_00570AE0(); virtual void v70_00570AE0(); virtual void v74_00570AE0(); virtual void v78_00570AE0(); virtual void v7c_00570AE0(); virtual void v80_00570AE0(); virtual void v84_00570AE0(); virtual void v88_00570AE0(); virtual void v8c_00570AE0(); virtual void v90_00570AE0(); virtual void v94_00570AE0(); virtual void v98_00570AE0(); virtual void v9c_00570AE0(); virtual void va0_00570AE0(); virtual void va4_00570AE0(); virtual void va8_00570AE0(); virtual void vac_00570AE0(); virtual void vb0_00570AE0(); virtual void vb4_00570AE0();  virtual TrafSim_00570AE0 *GetTrafficSim(); virtual void vbc_00570AE0(); virtual void vc0_00570AE0(); virtual void vc4_00570AE0(); virtual void vc8_00570AE0(); virtual void vcc_00570AE0(); virtual void vd0_00570AE0(); virtual void vd4_00570AE0(); virtual void vd8_00570AE0(); virtual void vdc_00570AE0(); virtual void ve0_00570AE0(); virtual void ve4_00570AE0(); virtual void ve8_00570AE0(); virtual void vec(); virtual void vf0_00570AE0(); virtual void vf4_00570AE0(); virtual void vf8_00570AE0(); virtual void vfc_00570AE0(); virtual void v100_00570AE0(); virtual void v104_00570AE0(); virtual void v108_00570AE0(); virtual void v10c_00570AE0(); virtual void v110_00570AE0(); virtual void v114_00570AE0(); virtual void v118_00570AE0(); virtual void v11c_00570AE0(); virtual void v120_00570AE0(); virtual void v124_00570AE0(); virtual void v128_00570AE0(); virtual void v12c_00570AE0(); virtual void v130_00570AE0(); virtual void v134_00570AE0(); virtual void v138_00570AE0(); virtual void v13c_00570AE0(); virtual void v140_00570AE0(); virtual void v144_00570AE0(); virtual void v148_00570AE0(); virtual void v14c_00570AE0(); virtual void v150_00570AE0(); virtual void v154_00570AE0(); virtual void v158_00570AE0(); virtual void v15c_00570AE0(); virtual void v160_00570AE0(); virtual void v164_00570AE0(); virtual void v168_00570AE0(); virtual void v16c_00570AE0(); virtual void v170_00570AE0(); virtual void v174_00570AE0(); virtual void v178_00570AE0();  virtual bool PositionToCell(float, float, int *, int *); };
extern ICity_00570AE0 *g_city_b43cec_00570AE0;
class cSC4Watercraft_00570AE0 {
public:
    cRZString *GetDebugExtraText();
    char pad_0xad[0x280]; int tow; char pad_0xad284[4]; unsigned char b288, b289; char pad_0x28a[0x2dc - 0x28a];
    float speed; float turn; char pad_0x2e4[0x2f4 - 0x2e4]; float px, py, pz; char pad_0x300[0x30c - 0x300];
    float ox, oy, oz;
};
#pragma code_seg(".text$00570AE0")
cRZString *cSC4Watercraft_00570AE0::GetDebugExtraText()
{
    static cRZString s;
    TrafSim_00570AE0 *sim = g_city_b43cec_00570AE0->GetTrafficSim();
    int cx = -1, cz = -1;
    g_city_b43cec_00570AE0->PositionToCell(px, pz, &cx, &cz);
    s.Sprintf("Tow: %d, (FT,MT): (%d,%d), (Q,D): (%d,%d), Turn: %3.2f, Speed: %3.2f, Cell(%3d,%3d), Pos(%3.2f,%3.2f,%3.2f), Ornt<%3.2f,%3.2f,%3.2f>",
              tow != 0, sim->a9c, sim->ac4, b289, b288, (double)turn, (double)speed, cx, cz,
              (double)px, (double)py, (double)pz, (double)ox, (double)oy, (double)oz);
    return &s;
}
#pragma code_seg()




