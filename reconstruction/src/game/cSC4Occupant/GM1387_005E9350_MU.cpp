#include <vector>
#include <algorithm>
#include "SC4MessageIDs.h"
struct IProps_5E_005E9350;
bool FUN_005ff510_005E9350(IProps_5E_005E9350*, unsigned, std::vector<unsigned long>&);
void FUN_005fe6b0_005E9350(IProps_5E_005E9350*, unsigned, const std::vector<unsigned long>&);
struct Occ_5E_005E9350 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual IProps_5E_005E9350* f18_005E9350();
        virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
        virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
        virtual void f3c_005E9350(unsigned, unsigned long);
    void AddOccupantGroup(unsigned long g);
};
#pragma code_seg(".text$005E9350")
void Occ_5E_005E9350::AddOccupantGroup(unsigned long g)
{
    IProps_5E_005E9350* p = f18_005E9350();
    std::vector<unsigned long> v;
    FUN_005ff510_005E9350(p, 0xaa1dd396, v);
    if (std::find(v.begin(), v.end(), g) == v.end()) {
        v.push_back(g);
        FUN_005fe6b0_005E9350(p, 0xaa1dd396, v);
        f3c_005E9350(kSC4MessageOccupantGroupChanged, g);
    }
}
#pragma code_seg()


