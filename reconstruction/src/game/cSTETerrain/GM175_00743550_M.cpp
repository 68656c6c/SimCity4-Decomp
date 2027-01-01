#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
void G175_Ev_00743550(unsigned id, int a, int b, int c, int d);
#pragma code_seg(".text$00743550")
bool cSTETerrain::SetSeaLevel(float altitude)
{
	if (altitude >= -10.1f && altitude <= 200.1f) {
		seaLevel = altitude;
		surfaceWater->ResetWaterToSeaLevel(bounds);
		G175_Ev_00743550(0x89171496, 0, 0, 0, 0);
		RedisplayTerrain(true, true, bounds, 0);
		return true;
	}
	return false;
}
#pragma code_seg()
