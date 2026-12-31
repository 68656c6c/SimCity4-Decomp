#include "cS3DVector3.h"
#include "cISTETerrain.h"
#include "cS3DTransform.h"

extern "C" double __cdecl floor(double);

class cISC4Effect
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void SetTransform(const cS3DTransform &transform); // +0x20
};

extern cISTETerrain *DAT_00b43cf4_005FB360;

class cSC4LocalGridHelper
{
public:
	void SetPosition(const cS3DVector3 &position);

private:
	cISC4Effect *mGrid;
};

// The corner of the terrain cell that holds the coordinate, moved in by a sixteenth of a cell.
// __forceinline because plain inline leaves two calls; the original expands them.
__forceinline float SnapToCell_005FB360(cISTETerrain *terrain, float coordinate)
{
	double cellWidth = terrain->CellWidth();
	double corner = floor(coordinate / cellWidth) * cellWidth;
	return corner + terrain->CellWidth() / 16.0;
}

// Moves the helper grid to the terrain cell under the position.
#pragma code_seg(".text$005FB360")
void cSC4LocalGridHelper::SetPosition(const cS3DVector3 &position)
{
	if (mGrid)
	{
		cISTETerrain *terrain = DAT_00b43cf4_005FB360;
		cS3DTransform transform;
		cS3DVector3 corner;
		corner.x = SnapToCell_005FB360(terrain, position.x);
		corner.y = position.y;
		corner.z = SnapToCell_005FB360(terrain, position.z);
		transform.SetScale(terrain->CellWidth() * 16.0f);
		transform.SetPosition(corner);
		mGrid->SetTransform(transform);
	}
}
#pragma code_seg()
