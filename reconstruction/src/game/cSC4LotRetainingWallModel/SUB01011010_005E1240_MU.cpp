#include "cISTETerrain.h"
#include "cISC4LotManager.h"
#include "cISC4Lot.h"
// cISC4Lot: +0x30, bit 0: flat foundation

struct cS3DVector3;

struct cSC4LotRetainingWallModel {
    char pad_0x00[0x78];
    signed char mSide;

    bool SegmentIsAdjacentToFlatLot(int, int, cISC4LotManager *, cISTETerrain *);
};

#pragma code_seg(".text$005E1240")
bool cSC4LotRetainingWallModel::SegmentIsAdjacentToFlatLot(
    int x, int z, cISC4LotManager *lots, cISTETerrain *terrain)
{
    int cellX = x;
    int cellZ = z;
    int width = terrain->CellCountX();
    int height = terrain->CellCountZ();

    if (mSide != 0) {
        if (mSide == 3) {
            // codegen-only: the test. Both arms do the same, cl merges them and drops the test; what is left of it is one
            // more use of x, which gives x and z the registers of the original. Inferred, the binary shows no trace of it.
            if (x > 0)
                --cellX;
            else
                --cellX;
        }
    } else {
        --cellZ;
    }

    if (cellX < 0 || cellZ < 0 || cellX >= width || cellZ >= height)
        return false;

    cISC4Lot *lot = lots->GetLot(cellX, cellZ, false);
    if (lot)
        return (lot->GetFlags() & 1) ? true : false;
    return false;
}
#pragma code_seg()
