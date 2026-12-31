extern bool DAT_00aaab9c_0065A3F0[];
extern int DAT_00aaaba0_0065A3F0[];
struct cSC4UndergroundOccupant_0065A3F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void SetNetworkFlag(int f); virtual void ClearNetworkFlag_0065A3F0(int f);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual unsigned char GetRotation_0065A3F0(); virtual char GetFlip_0065A3F0();
    char unknown_0x04[0xf8];
    unsigned fc;
    int p100;
    unsigned char m104;
    char pad_0x105[0x143];
    bool m248, m249, m24a;
    void SetQuadFlipAndTriHide();
};
#pragma code_seg(".text$0065A3F0")
void cSC4UndergroundOccupant_0065A3F0::SetQuadFlipAndTriHide()
{
    switch (fc) {
    case 0x200:
        switch (m104) {
        case 2: case 0x81:
            m248 = 0; m249 = 0; m24a = 1;
            break;
        case 0: case 0x83:
            m248 = 0; m249 = 1; m24a = 0;
            break;
        case 1: case 0x82:
            m248 = 1; m249 = 1; m24a = 0;
            break;
        case 3: case 0x80:
            m248 = 1; m249 = 0; m24a = 1;
            break;
        }
        break;
    default:
        m248 = 0; m249 = 1; m24a = 1;
        break;
    case 0x800: case 0xa00: case 0xc00: case 0x1400: case 0x1e00:
        {
            unsigned i = GetRotation_0065A3F0();
            char fl = GetFlip_0065A3F0();
            m248 = DAT_00aaab9c_0065A3F0[i];
            switch (DAT_00aaaba0_0065A3F0[i]) {
            case 1:
                m249 = 0; m24a = 1;
                break;
            case 0:
                m249 = 1; m24a = 0;
                break;
            }
            if (fl) {
                m248 = !m248;
                m249 = !m249;
                m24a = !m24a;
            }
        }
        break;
    }
    if (m248) SetNetworkFlag(0x1000000); else ClearNetworkFlag_0065A3F0(0x1000000);
    if (m249) ClearNetworkFlag_0065A3F0(0x2000000); else SetNetworkFlag(0x2000000);
    if (m24a) ClearNetworkFlag_0065A3F0(0x4000000); else SetNetworkFlag(0x4000000);
}
#pragma code_seg()
