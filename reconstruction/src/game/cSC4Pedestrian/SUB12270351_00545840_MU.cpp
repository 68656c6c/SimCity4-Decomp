// 00545840: turns away from another occupant that stands within one unit; at most one per call.
#include <math.h>
#include <list>
#include "cISC4Occupant.h"
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4OccupantManager.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern float DAT_00b228dc_00545840;   // fill value of an unset vector component
// a running sum in the order y, z, x, as in 006C35F0: the original adds the squares in this order (0x005459CF), and
// cl orders the terms of a single expression z, y, x
inline float LengthSquared_00545840(const cS3DVector3 &v)
{
	float sum = v.y * v.y;
	sum += v.z * v.z;
	sum += v.x * v.x;
	return sum;
}
inline float Length(const cS3DVector3 &v) { return sqrtf(LengthSquared_00545840(v)); }

class cISC4Occupant_00545840 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00545840(); virtual void vfn_0x10_00545840();
	virtual cISC4Occupant_00545840 *AsOccupant_00545840();   // 0x14
	virtual void vfn_0x18_00545840();
	virtual void vfn_0x1c_00545840();
	virtual void GetPosition(cS3DVector3 *position);   // 0x20
};
typedef std::list<cISC4Occupant_00545840 *, cGZAllocatorServiceSTLAllocator<cISC4Occupant_00545840 *> > cOccupantList_00545840;
extern cISC4OccupantManager *DAT_00b43d0c_00545840;

extern cRZRandomSuper DAT_00b21d78_00545840;

// the occupants of type 0x496E5783
class cSC4Automaton_00545840 : public cISC4Occupant_00545840
{
	cSC4Automaton_00545840() : mPushOffset(DAT_00b228dc_00545840) { }
public:
	bool PushNeighbour(const cS3DVector3 &position, float elapsed);

	uint8_t pad_0x004[0x254 - 4];
	bool mbPushed;               // +0x254
	cS3DVector3 mPushOffset;     // +0x258
	uint8_t pad_0x264[4];
	float mTimeSinceCheck;       // +0x268
};

#pragma code_seg(".text$00545840")
bool cSC4Automaton_00545840::PushNeighbour(const cS3DVector3 &position, float elapsed)
{
	bool found = false;
	mTimeSinceCheck += elapsed;
	if (mTimeSinceCheck >= 500.0f)
	{
		mTimeSinceCheck = 0.0f;
		cOccupantList_00545840 occupants;
		cS3DVector3 minimum(position.x - 1.0f, position.y, position.z - 1.0f);
		cS3DVector3 maximum(position.x + 1.0f, position.y + 2.0f, position.z + 1.0f);
		cISC4Occupant_00545840 *self = AsOccupant_00545840();
		cISC4OccupantManager *manager = DAT_00b43d0c_00545840;
		manager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const float *>(&minimum), reinterpret_cast<const float *>(&maximum), 0x496e5783, 10);
		for (cOccupantList_00545840::iterator it = occupants.begin(), last = occupants.end(); it != last && !found; ++it)
		{
			cISC4Occupant_00545840 *other = *it;
			if (other != self)
			{
				cS3DVector3 offset(DAT_00b228dc_00545840);
				other->GetPosition(&offset);
				offset = offset - position;
				float distance = Length(offset);
				if (distance < 1.0f)
				{
					if (distance < 0.01f)
					{
						offset.x = (float)DAT_00b21d78_00545840.RandomDoubleRangeUniform(-0.5, 0.5);
						offset.z = (float)DAT_00b21d78_00545840.RandomDoubleRangeUniform(-0.5, 0.5);
						offset.y = 0.0f;
					}
					cSC4Automaton_00545840 *neighbour = static_cast<cSC4Automaton_00545840 *>(other);
					neighbour->mbPushed = true;
					neighbour->mPushOffset = offset;
					found = true;
				}
			}
		}
		manager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
	return found;
}
#pragma code_seg()
