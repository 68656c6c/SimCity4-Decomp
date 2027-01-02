// Picks a runway end at random. The weight of an end is how much the steepest slope in the way exceeds the climb or descent slope;
// for a take-off the other end then becomes the start.
// The name of the private manager class is inferred.
#include <math.h>
#include <vector>
#include <algorithm>
#pragma intrinsic(sqrt)
#include "cISC4City.h"
#include "cRZRandom.h"
#include "cSC4Airplane.h"

extern const float g_one_b098f4_00502520;   // 1.0f, not folded by the original compiler

inline void Normalize(cS3DVector3 &v)
{
	float scale = g_one_b098f4_00502520 / (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	v.x *= scale;
	v.y *= scale;
	v.z *= scale;
}
typedef std::vector<cS3DVector3> cPointVector_00502520;

// (the game's vector takes the resize value by reference: 0x464BD0)
template <class T> class cGameVector_00502520 : public std::vector<T>
{
public:
	void resize(size_type n, const T &fill)
	{
		if (n < size())
			erase(begin() + n, end());
		else
			insert(end(), n - size(), fill);
	}
};

class cISC4AircraftManager_00502520
{
public:
	void GetRunwayEnds(const cS3DVector3 &airport, cPointVector_00502520 &ends);   // 0x4FC7B0
};
extern cISC4City *DAT_00b43cec_00502520;
extern cRZRandomSuper *DAT_00b21af4_00502520;

#pragma code_seg(".text$00502520")
void cSC4Airplane::PickRunwayDirection(const cS3DVector3 &airport, cS3DVector3 &runwayStart, cS3DVector3 &runwayDirection, bool landing)
{
	cISC4AircraftManager_00502520 *manager = reinterpret_cast<cISC4AircraftManager_00502520 *>(DAT_00b43cec_00502520->GetAircraftManager());
	cPointVector_00502520 ends;
	manager->GetRunwayEnds(airport, ends);
	int32_t count = ends.size();
	if (count >= 2 && count % 2 == 0)
	{
		cGameVector_00502520<double> weights;
		weights.resize(count, 0.0);
		for (uint32_t i = 0; i < ends.size(); i += 2)
		{
			const cS3DVector3 &nearEnd = ends[i];
			const cS3DVector3 &farEnd = ends[i + 1];
			cS3DVector3 along;
			along = farEnd - nearEnd;
			along.y = 0.0f;
			Normalize(along);
			float limit = landing ? descentSlope : climbSlope;
			weights[i] = std::max(0.0f, EvaluateClearance(nearEnd, along) - limit);
			float limitBack = landing ? descentSlope : climbSlope;
			weights[i + 1] = std::max(0.0f, EvaluateClearance(farEnd, -along) - limitBack);
		}
		int32_t first = DAT_00b21af4_00502520->RandWeighted(count, &*weights.begin());
		int32_t second = (first & 1) == 0 ? first + 1 : first - 1;
		if (!landing)
			std::swap(first, second);
		runwayStart = ends[first];
		runwayDirection = ends[second] - runwayStart;
		Normalize(runwayDirection);
		runwayEnd = ends[second];
		return;
	}
	Remove(false);
}
#pragma code_seg()
