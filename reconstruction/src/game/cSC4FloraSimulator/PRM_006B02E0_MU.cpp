#include "cISTETerrain.h"
#include "cSC4FloraSimulator.h"

extern float gRoundingShift_00AB12C4;   // 12582912.0f
inline int FloorToInt(float value)
{
	float shifted = (value - 0.5f) + gRoundingShift_00AB12C4;
	int result = *(int *)&shifted - 0x4b400000;
	if (value == (float)(result + 1))
		result = result + 1;
	return result;
}
inline const int &Min(const int &a, const int &b) { return b < a ? b : a; }
inline const int &Max(const int &a, const int &b) { return a < b ? b : a; }

#pragma code_seg(".text$006B02E0")
int cSC4FloraSimulator::GetElevationIndex(float x, float z, bool isAquatic)
{
	float seaLevel = terrain->GetSeaLevel();
	float altitude = terrain->GetAltitude(x, z);
	if (isAquatic)
	{
		int depth = FloorToInt((seaLevel - altitude) * elevationScale);
		return Max(0, Min(depth, 15));
	}
	int elevation = FloorToInt((altitude - seaLevel) * elevationScale);
	return Max(0, Min(elevation, 15));
}
#pragma code_seg()
