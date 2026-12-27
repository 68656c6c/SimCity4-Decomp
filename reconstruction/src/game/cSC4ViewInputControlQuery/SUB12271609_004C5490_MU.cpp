#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vfn_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

// cSC4ViewInputControlQuery_004C5490::GetMayorRatingPercent: average mayor rating of the lot under an occupant, as a percentage.
struct cS3DVector3_004C5490 { float x, y, z; };
// plain cells: the frame holds two 8-byte locals (+0x08 and +0x10) beside the rectangle
struct SC4Cell_004C5490 { int x, z; };
struct SC4CellBounds_004C5490 { int firstX, firstZ, lastX, lastZ; };   // inclusive

class cISC4Occupant_004C5490 { public: V4 V4 virtual void GetPosition(cS3DVector3_004C5490 *position); };                  // +0x20
class cISC4Lot_004C5490 { public: V4 V4 V4 V1 V1 virtual void GetBoundingRect(SC4CellBounds_004C5490 *bounds); };                 // +0x38
class cISC4LotManager_004C5490 { public: V4 V1 V1 virtual cISC4Lot_004C5490 *GetLot(int x, int z, bool flag); };             // +0x18
class cISC4City_004C5490 { public: V64 V16 V4 V4 V4 V1 V1 V1 virtual void PositionToCell(float x, float z, int *cellX, int *cellZ); };   // +0x17c
class cISC4AuraSimulator_004C5490 { public: V4 V1 virtual signed char GetAuraValue(int x, int z); };     // +0x14

extern cISC4City_004C5490 *gCity_004C5490;
extern cISC4LotManager_004C5490 *gLotManager_004C5490;
extern cISC4AuraSimulator_004C5490 *gAuraSimulator_004C5490;

class cSC4ViewInputControlQuery_004C5490 { public: static float GetMayorRatingPercent(cISC4Occupant_004C5490 *occupant); };

#pragma code_seg(".text$004C5490")
float cSC4ViewInputControlQuery_004C5490::GetMayorRatingPercent(cISC4Occupant_004C5490 *occupant)
{
	float percent = 0;
	cS3DVector3_004C5490 position;
	int cellX, cellZ;
	occupant->GetPosition(&position);
	gCity_004C5490->PositionToCell(position.x, position.z, &cellX, &cellZ);
	cISC4Lot_004C5490 *lot = gLotManager_004C5490->GetLot(cellX, cellZ, false);
	if (lot)
	{
		SC4CellBounds_004C5490 bounds;
		lot->GetBoundingRect(&bounds);
		SC4Cell_004C5490 first = { bounds.firstX, bounds.firstZ };
		SC4Cell_004C5490 last = { bounds.lastX, bounds.lastZ };
		unsigned int sum = 0, count = 0;
		for (int x = first.x; x <= last.x; ++x)
		{
			for (int z = first.z; z <= last.z; ++z)
			{
				sum += gAuraSimulator_004C5490->GetAuraValue(x, z) + 128;
				++count;
			}
		}
		percent = (float)sum / (float)count * (100.0f / 255.0f);
	}
	return percent;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
