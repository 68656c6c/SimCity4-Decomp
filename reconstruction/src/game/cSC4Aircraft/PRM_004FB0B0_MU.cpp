#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISTETerrain.h"
#include "cSC4Aircraft.h"

extern cISTETerrain *DAT_00b43cf4_004FB0B0;
extern cISC4LotManager *DAT_00b43d08_004FB0B0;
__forceinline const float &Max_4fb_004FB0B0(const float &a, const float &b) { return a < b ? b : a; }

// The height of the lot below the position if bit 0 of its flags is set, else that of the ground or the water, whichever is higher.
// Outside the city it is the sea level.
#pragma code_seg(".text$004FB0B0")
float cSC4Aircraft::GetAltitude(const cS3DVector3 &position) const
{
	float pointX;
	float ground;
	cISTETerrain *terrain = DAT_00b43cf4_004FB0B0;
	{
		float z = position.z;
		float x = position.x;
		if (!terrain->LocationIsInBounds(x, z))
			return terrain->GetSeaLevel();
		{
			float groundZ = position.z;
			float groundX = position.x;
			ground = terrain->GetAltitude(groundX, groundZ);
			{
				float waterZ = position.z;
				pointX = position.x;
				float water = terrain->GetWaterLevel(pointX, waterZ);
				float height = Max_4fb_004FB0B0(ground, water);
				cISC4Lot *lot = DAT_00b43d08_004FB0B0->GetLot(position);
				if (lot)
				{
					if (lot->GetFlags() & 1)
						return lot->GetAltitude();
				}
				return height;
			}
		}
	}
}
#pragma code_seg()
