#include "SC4MessageIDs.h"
struct G177_Msg_006BF0D0_006BF0D0 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
    virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int GetData();
};
struct G177_P_006BF0D0_006BF0D0 { int vp; void Fn_006BE7B0(int a); };
struct G177_S_006BF0D0_006BF0D0 {
    char pad_0x0[0x30 - 0];
    unsigned char f30;
    char unknown_0x31[3];
    int f34;
    bool DoMessage(G177_Msg_006BF0D0_006BF0D0 *m);
};
#pragma code_seg(".text$006BF0D0")
bool G177_S_006BF0D0_006BF0D0::DoMessage(G177_Msg_006BF0D0_006BF0D0 *m)
{
    switch (m->GetType())
    {
        case 0x66956810:
        break;
        case kSC4MessageSimNewMonth:
        if (f30 != 0 && f34 == 9)
        {
            f30 = 0;
            f34 = 0;
        }
        break;
        case kSC4MessageSimNewDay:
        ((G177_P_006BF0D0_006BF0D0 *)((char *)this - 4))->Fn_006BE7B0(5);
        break;
        case kSC4MessageSimIdle:
        ((G177_P_006BF0D0_006BF0D0 *)((char *)this - 4))->Fn_006BE7B0(m->GetData());
        break;
        case kSC4MessageZoningChange:
        case kSC4MessageTerrainHeightsChanged:
        case kSC4MessageWaterHeightsChanged:
        f30 = 1;
        break;
        case kSC4MessageInsertOccupant:
        f30 = 1;
        break;
        case kSC4MessageRemoveOccupant:
        f30 = 1;
        break;
        default:
        return true;

    }
    return true;
}
#pragma code_seg()
