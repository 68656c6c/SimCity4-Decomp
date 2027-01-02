#include "cS3DVector3.h"
#include "cISC4City.h"
#define VSLOT_(a, b) a##b
#define VSLOT(a, b) VSLOT_(a, b)
#define V1 virtual void VSLOT(vfn_pad_, __COUNTER__)();
#define V2 V1 V1
#define V4 V2 V2
#define V8 V4 V4
#define V16 V8 V8

class cISC4Occupant_004BCB00
{
public:
	V16 V4 V2
	virtual bool vfn_0x58(int kind) = 0;          // +0x58
	V8 V4 V2 V1
	virtual unsigned vfn_0x98(int kind) = 0;      // +0x98
};

class cISC4OccupantGrid_004BCB00
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual cISC4Occupant_004BCB00 *GetOccupant(int cellX, int cellZ, unsigned type, int which) = 0;   // +0x20
};

extern cISC4City *DAT_00b43cec_004BCB00;
extern cISC4OccupantGrid_004BCB00 *DAT_00b43d54_004BCB00;

#pragma code_seg(".text$004BCB00")
void __stdcall FindRoadCenterAndOrientation(cS3DVector3 *pos, int *orientation)
{
	int cellX, cellZ;
	bool has[4];
	bool corner[4];
	*orientation = 1;
	DAT_00b43cec_004BCB00->PositionToCell(pos->x, pos->z, cellX, cellZ);
	cS3DVector3 offset(0.0f, 0.0f, 0.0f);
	cISC4Occupant_004BCB00 *occupant = DAT_00b43d54_004BCB00->GetOccupant(cellX, cellZ, 0x40b, 0);
	if (occupant)
	{
		int count = 0;
		int kind = 3;
		if (occupant->vfn_0x58(0))
			kind = 0;
		if (occupant->vfn_0x58(10))
			kind = 10;
		if (occupant->vfn_0x58(1))
			kind = 1;
		unsigned sides = occupant->vfn_0x98(kind);
		for (int i = 0; i < 4; i++)
		{
			unsigned side = sides & 7;
			has[i] = side != 0;
			if (has[i])
				count++;
			corner[i] = side == 1 || side == 3;
			sides >>= 8;
		}
		if (count == 1)
		{
			if (!has[1] && !has[3])
				*orientation = count;
			else
				*orientation = 0;
		}
		else if (count == 2 || count == 3)
		{
			if (has[0] && has[2] && !corner[2])
				*orientation = 1;
			else if (has[1] && has[3] && !corner[1])
				*orientation = 0;
			else if (has[0] && has[1] && corner[1])
			{
				*orientation = 2;
				offset.x = -4.0f;
				offset.z = -4.0f;
			}
			else if (has[2] && has[3] && corner[3])
			{
				*orientation = 2;
				offset.x = 4.0f;
				offset.z = 4.0f;
			}
			else if (has[0] && has[3] && corner[3])
			{
				*orientation = 3;
				offset.x = -4.0f;
				offset.z = 4.0f;
			}
			else if (has[1] && has[2] && corner[2])
			{
				*orientation = 3;
				offset.x = 4.0f;
				offset.z = -4.0f;
			}
		}
	}
	DAT_00b43cec_004BCB00->CellCenterToPosition(cellX, cellZ, pos->x, pos->z);
	*pos += offset;
}
#pragma code_seg()
