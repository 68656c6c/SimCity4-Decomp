#include "cS3DVector3.h"
#include "cSC4City.h"

class cISC4Lot_0072A1C0;
class cSC4LotManager_0072A1C0 {
public:
    virtual void vfn_0x00_0072A1C0(); virtual void vfn_0x04_0072A1C0(); virtual void vfn_0x08_0072A1C0();
    virtual void vfn_0x0c_0072A1C0(); virtual void vfn_0x10_0072A1C0();
    virtual cISC4Lot_0072A1C0* GetLot(int cellX, int cellZ, bool flag);                        // +0x18 (cl lays out overloads in reverse)
    virtual cISC4Lot_0072A1C0* GetLot(const cS3DVector3& position);                            // +0x14
    char pad_0x04[0x1c];
    cSC4City* city;                                                                            // +0x20
};
#pragma code_seg(".text$0072A1C0")
cISC4Lot_0072A1C0* cSC4LotManager_0072A1C0::GetLot(const cS3DVector3& position)
{
    float z = position.z;
    float x = position.x;
    if (city->LocationIsInBounds(x, z)) {
        int cellX, cellZ;
        city->PositionToCell(position.x, position.z, cellX, cellZ);
        return GetLot(cellX, cellZ, false);
    }
    return 0;
}
#pragma code_seg()
