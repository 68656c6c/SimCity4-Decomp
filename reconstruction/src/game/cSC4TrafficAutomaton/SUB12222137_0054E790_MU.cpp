#include <math.h>
#include "cSC4TrafficAutomaton.h"
inline void Normalize(cS3DVector3 &v)
{
	float vz = v.z, vy = v.y, vx = v.x;
	float scale = 1.0f / sqrtf(vx * vx + vy * vy + vz * vz);
	v.x = scale * v.x;
	v.y = scale * v.y;
	v.z = scale * v.z;
}
#pragma code_seg(".text$0054E790")
bool cSC4TrafficAutomaton::ApplyAttractionWeight(cISC4NetworkOccupant *occupant, float (*weights)[4])
{
	bool applied = false;
	if (occupant)
	{
		if (GetChaseVector(attraction))
		{
			attractionStrength = 100.0f;
			applied = true;
		}
		else if (attractionController && !CheckAutomataFlag(0x4000))
			applied = true;
		if (applied)
		{
			GetTrafficAutomataManager();
			Normalize(attraction);
			unsigned char edge;
			GetEdgeFromVector(occupant, attraction, edge, true);
			unsigned char oppositeEdge = (edge + 2) % 4;
			float share = fabsf(attractionStrength) * 0.01f;
			if (edge != 0xff)
			{
				for (unsigned char from = 0; from < 4; from++)
				{
					if (occupant->PathConnectionExists(0, from, edge))
					{
						float &opposite = weights[from][oppositeEdge];
						float moved = opposite;
						if (!(moved > 100.0f))
							moved = 100.0f;
						moved *= share;
						weights[from][edge] += moved;
						float rest = opposite - moved;
						if (!(rest > 0.0f))
							rest = 0.0f;
						opposite = rest;
					}
				}
			}
		}
	}
	return applied;
}
#pragma code_seg()
