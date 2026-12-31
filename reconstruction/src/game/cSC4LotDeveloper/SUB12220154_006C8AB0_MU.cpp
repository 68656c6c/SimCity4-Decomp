#include "cRZRect.h"
#include "cS3DVector3.h"
#include "cISC4Lot.h"

struct cISC4FoundationManager_006C8AB0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual bool AddFoundation(int type, int kind, const cS3DVector3 *position, float width, float depth, int facing, float lowest);   // +0x5c
};
void __cdecl UpdateRetainingWalls_006C8AB0(cISC4Lot *lot, int flag);   // 0x005E3070
void __cdecl RefreshRetainingWalls_006C8AB0(cISC4Lot *lot);            // 0x005E3960
struct cSC4LotDeveloper_006C8AB0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual float GetLowestOrHighestAreaAltitude_006C8AB0(const cRZRect *area, int highest, int flag);          // +0x44
	virtual void vfn_0x48();
	virtual void LevelAreaInternalVertices_006C8AB0(const cRZRect *area, float altitude, int, int, cISC4Lot *lot);   // +0x4c
	virtual void LevelBorderingVertices_006C8AB0(const cRZRect *area, float altitude, int, cISC4Lot *lot);      // +0x50
	char pad_0x4[0x14];
	cISC4FoundationManager_006C8AB0 *foundationManager;                // +0x18
	float GetLowestNeighbourAltitude_006C8AB0(cISC4Lot *lot);          // 0x006C7630
	void GetCornerAltitudes_006C8AB0(const cRZRect *area, float *corners, int flag);                            // 0x006C4360
	float PickLotAltitude_006C8AB0(cISC4Lot *lot, float lowest, float highest, float *corners);                 // 0x006C5360
	void UpdateNeighbours_006C8AB0(cISC4Lot *lot);                     // 0x006C7720
	bool AddLotFoundation(cISC4Lot *lot, int type, bool keepAltitude, bool levelTerrain, bool addWalls);
};
#pragma code_seg(".text$006C8AB0")
bool cSC4LotDeveloper_006C8AB0::AddLotFoundation(cISC4Lot *lot, int type, bool keepAltitude, bool levelTerrain, bool addWalls)
{
	cS3DVector3 position;
	lot->GetCenter(reinterpret_cast<float *>(&position));
	cRZRect area;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(area));
	int facing = lot->GetFacing();
	// (right and bottom belong to the rectangle here, hence + 1)
	float width = (float)((area.Width() + 1) * 16);
	float depth = (float)((area.Height() + 1) * 16);
	float lowest = GetLowestNeighbourAltitude_006C8AB0(lot);
	float highest = GetLowestOrHighestAreaAltitude_006C8AB0(&area, 0, 1);
	if (keepAltitude)
		position.y = lot->GetAltitude();
	else
	{
		float corners[4];
		GetCornerAltitudes_006C8AB0(&area, corners, 1);
		position.y = PickLotAltitude_006C8AB0(lot, lowest, highest, corners);
	}
	if (levelTerrain)
	{
		if (area.right - area.left > 1 && area.bottom - area.top > 1)
			LevelAreaInternalVertices_006C8AB0(&area, position.y - 0.5f, 1, 1, lot);
		LevelBorderingVertices_006C8AB0(&area, position.y, 1, lot);
	}
	bool added = foundationManager->AddFoundation(type, 2, &position, width, depth, facing, lowest);
	lot->SetAltitude(position.y);
	unsigned flags = lot->GetFlags();
	lot->SetFlags((flags & ~4u) | 3);
	if (addWalls && position.y < highest)
	{
		UpdateRetainingWalls_006C8AB0(lot, 1);
		UpdateNeighbours_006C8AB0(lot);
		RefreshRetainingWalls_006C8AB0(lot);
	}
	return added;
}
#pragma code_seg()
