#include <math.h>
#include <vector>
#include "cS3DVector3.h"
#pragma intrinsic(fabs, sqrt)

extern const float DAT_00b0a068_0055D210;    // 1.0f
extern float DAT_00b22978_0055D210;          // fill value of an unset vector component

__forceinline cS3DVector3 operator/(const cS3DVector3 &vector, float f)
{ return vector * (DAT_00b0a068_0055D210 / f); }

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt((double)(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z)); }

__forceinline bool IsNear(const cS3DVector3 &vector, const cS3DVector3 &o)
{
	return (float)fabs(vector.x - o.x) < 0.0001f && (float)fabs(vector.y - o.y) < 0.0001f && (float)fabs(vector.z - o.z) < 0.0001f;
}

extern const cS3DVector3 kInvalidDirection_0055D210;
inline float Min_0055D210(float a, float b) { return a < b ? a : b; }
typedef std::vector<cS3DVector3> cPathPoints_0055D210;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
class cPathFollower_0055D210
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void SetPath(cS3DVector3 &position, cPathPoints_0055D210 *path);   // +0x4c
};

class cSC4Vehicle_0055D210
{
public:
	V16
	virtual void MoveTo_0055D210(const cS3DVector3 &position, const cS3DVector3 &direction);   // +0x40
	V4 V4 V4 V1
	virtual void SetAutomataFlag(int flag, int on);                      // +0x78
	virtual bool CheckAutomataFlag_0055D210(int flag);                              // +0x7c
	V16 V16 V16 V16 V16 V16 V4 V1
	virtual bool InterpolateAlongPath_0055D210(float distance, const cS3DVector3 &from, cS3DVector3 &to, int &segment,
		cPathPoints_0055D210 *path, float &remaining);                    // +0x214
	V16 V1
	virtual float GetSafeDistance_0055D210();                                  // +0x25c

	bool StartTripBase_0055D210(int, int, int);
	bool StartTrip(int occupant, int pathKey, int arg);

	char pad_0x004[0x4c - 4];
	cS3DVector3 center;                 // +0x4c
	char pad_0x058[0x7c - 0x58];
	float length;                       // +0x7c
	char pad_0x080[0x1f0 - 0x80];
	cPathFollower_0055D210 *follower;            // +0x1f0
	char pad_0x1f4[0x1f8 - 0x1f4];
	cPathPoints_0055D210 *path;                  // +0x1f8
	int segment;                        // +0x1fc
	char pad_0x200[0x260 - 0x200];
	float distance;                     // +0x260
	cS3DVector3 front;                  // +0x264
	cS3DVector3 heading;                // +0x270
};

#pragma code_seg(".text$0055D210")
bool cSC4Vehicle_0055D210::StartTrip(int occupant, int pathKey, int arg)
{
	bool started = StartTripBase_0055D210(occupant, pathKey, arg);
	if (!started || !path || CheckAutomataFlag_0055D210(0x2000))
		return started;
	if (distance > 0.0f)
	{
		float step = Min_0055D210(distance, GetSafeDistance_0055D210());
		distance = step;
		cS3DVector3 direction(DAT_00b22978_0055D210);
		cS3DVector3 start = (*path)[0];
		if (InterpolateAlongPath_0055D210(step, start, front, segment, path, distance))
			direction = (*path)[segment + 1] - (*path)[segment];
		else
		{
			unsigned int count = path->size();
			direction = (*path)[count - 1] - (*path)[count - 2];
		}
		float size = Length(direction);
		if (size > 1e-05f)
		{
			direction *= DAT_00b0a068_0055D210 / size;
			if (!IsNear(heading, kInvalidDirection_0055D210))
				direction = (direction + direction + heading) / 3.0f;
		}
		else
		{
			direction = heading;
		}
		center = front - direction * length * 0.5f;
		MoveTo_0055D210(center, direction);
		heading = direction;
		SetAutomataFlag(0x20, 0);
		return started;
	}
	follower->SetPath(front, path);
	return started;
}
#pragma code_seg()
