// cSC4Train_005591A0::DoPlayerDriveTick: a train that is driven by the player. Speed and overspeed noise, the switches in front
// of the engine, the way along the path in up to six steps, then sound, headlight and camera. Classes as in 00558510,
// 00559C30 and 0056E5C0.
#include <math.h>
#include <deque>
#include <vector>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "cS3DTransform.h"
#include "cS3DVector2.h"
#include "cRZRandom.h"
#pragma intrinsic(fabs, sqrt, atan2)

extern const float DAT_00b0a090_005591A0;    // 1.0f
extern float DAT_00b22964_005591A0;          // fill value of an unset vector component

inline bool IsNear_005591A0(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return (float)fabs(a.x - b.x) < 0.0001f && (float)fabs(a.y - b.y) < 0.0001f && (float)fabs(a.z - b.z) < 0.0001f;
}
extern const cS3DVector3 DAT_00b09a04_005591A0;    // marks a vector that is not valid
typedef std::vector<cS3DVector3> cPathPoints_005591A0;
struct tPathNode_005591A0 { cS3DVector3 position; float distance; };   // deque element, contents inferred
typedef std::deque<tPathNode_005591A0> cPathNodes_005591A0;

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cSC4PathInfo
{
public:
	V1 V1 V1
	virtual const cPathPoints_005591A0 *GetPath(uint32_t key, int arg);              // +0x0c
	V1 V1
	virtual std::vector<uint32_t> GetPathsNearStartPoint(int side, const cS3DVector3 &position, uint8_t from, uint8_t to, float tolerance);   // +0x18
};
class cISC4Occupant
{
public:
	V4 V4
	virtual void GetPosition(cS3DVector3 &position);                        // +0x20
};
class cISC4NetworkOccupant
{
public:
	V16 V16 V16
	virtual cISC4Occupant *AsOccupant();                                    // +0xc0
	virtual cSC4PathInfo *GetPathInfo();                                    // +0xc4
};
struct cNetworkTileInfo_005591A0
{
	cISC4NetworkOccupant *occupant;
	char pad_0x04[0x54 - 4];
	cNetworkTileInfo_005591A0 *next;                                                 // +0x54
};
class cISC4TrafficNetwork_005591A0
{
public:
	V4 V4 V4 V1 V1 V1
	virtual cNetworkTileInfo_005591A0 *GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *tile, uint8_t direction, bool arg, int pathType) const;   // +0x3c
	V16 V4 V4
	virtual uint32_t GetTrainJunctionPath(cISC4NetworkOccupant *tile, uint8_t direction);   // +0xa0
	V1
	virtual bool ToggleTrainJunction(cISC4NetworkOccupant *tile);                    // +0xa8
};
extern cISC4TrafficNetwork_005591A0 *DAT_00b43d54_005591A0;

class cSoundPlayer_005591A0
{
public:
	V4 V4 V1
	virtual void SetPitch(float pitch);                                     // +0x24
};
cSoundPlayer_005591A0 *GetSoundPlayer_005591A0();                                             // 0x00602640
class cSC4AudioSoundManager_005591A0
{
public:
	bool StartSound(int sound, int id);                                      // 0x004F7D20
	bool SetSoundPosition(int id, float x, float y, float z);               // 0x004F7D90
};
cSC4AudioSoundManager_005591A0 *GetAudioSoundManager_005591A0();                              // 0x004BB9E0
int GenerateNewInstanceId_005591A0();                                                       // 0x004F7BB0

extern cRZRandomSuper DAT_00b21d78_005591A0;

struct cDriveParameters_005591A0
{
	char pad_0x00[8];
	float maximumSpeed;                 // +0x08
	char pad_0x0c[4];
	float acceleration;                 // +0x10
	float deceleration;                 // +0x14
	char pad_0x18[0x4c - 0x18];
	float overspeedTime;                // +0x4c
	char pad_0x50[0x5c - 0x50];
	float field_0x5c;
};
class cSC4OccupantGroupTemplate
{
public:
	cDriveParameters_005591A0 *GetPlayerDriveParams()                                // 0x0046B4A0
	{
		if (driveParameters)
			return driveParameters;
		if (groupTemplate)
			return groupTemplate->GetPlayerDriveParams();
		return 0;
	}
	char pad_0x00[0x0c];
	cSC4OccupantGroupTemplate *groupTemplate;  // +0x0c
	char pad_0x10[0x64 - 0x10];
	cDriveParameters_005591A0 *driveParameters;  // +0x64
};
// A value that moves from start to target over the duration.
struct cTimedValue
{
	float start, target;
	float duration, elapsed;
	float GetCurrent();                                                     // 0x004FA960
	void Set(float newTarget, float newDuration);                           // 0x004FDF90
};
class cISC4VisualEffect
{
public:
	V4 V4
	virtual void SetSourceTransform(const cS3DTransform *transform);              // +0x20
};
struct cFollowState_005591A0
{
	cS3DVector2 position;               // +0x00, x and z
	cS3DVector2 velocity;               // +0x08
	float height;                       // +0x10
	char pad_0x14[4];
	float heading;                      // +0x18
	char pad_0x1c[0x28 - 0x1c];
	float heightOffset;                 // +0x28
};
struct cPlayerDriveState_005591A0
{
	char pad_0x00[0x28];
	float throttle;                     // +0x28
	float targetSpeed;                  // +0x2c
	char pad_0x30[0x38 - 0x30];
	cS3DVector3 frontDirection;         // +0x38
	cS3DVector3 rear;                   // +0x44
	cS3DVector3 rearDirection;          // +0x50
	char pad_0x5c[4];
	uint32_t field_0x60;
	char pad_0x64[0x70 - 0x64];
	cFollowState_005591A0 **follow;              // +0x70
	cISC4VisualEffect *headlight;       // +0x74
	char pad_0x78[0x80 - 0x78];
	float backward;                     // +0x80
	char pad_0x84[0xed - 0x84];
	bool switchTrack;                   // +0xed
};

// codegen-only: __forceinline, cl calls the plain function here (tested); the binary expands all four
__forceinline float Clamp_005591A0(float value, float low, float high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}
// smallest integer that is not less than value; as in 005B8B50
inline int Ceiling_005591A0(float value)
{
	// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float rounded = value + 0.5f;
	rounded += 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int previous = result - 1;
	if (value == (float)previous)
		result = previous;
	return result;
}

class cSC4Automaton
{
public:
	V4 V4 V4 V1
	virtual void Remove(bool);                                                   // +0x34
	V1 V1
	virtual void MoveTo(const cS3DVector3 &position, const cS3DVector3 &direction);   // +0x40
	V1 V4 V4 V4
	virtual void SetAutomataFlag(uint32_t flag, bool on);                                     // +0x78
	V1 V16 V4 V4
	virtual cPlayerDriveState_005591A0 *GetState();                           // +0xe0
	V4 V4 V1 V1
	virtual cSC4OccupantGroupTemplate *GetAutomataGroup();                                        // +0x10c
	V64 V1
	virtual bool InterpolateAlongPath_005591A0(float distance, const cS3DVector3 &from, cS3DVector3 &to, int &segment,
		cPathPoints_005591A0 *path, float &remaining);                                   // +0x214
	V16 V16 V4 V4 V1
	virtual uint32_t GetDesiredLookaheadCount_005591A0();                                       // +0x2bc
	V4 V1 V1
	virtual void FindBackPosition_005591A0(const cS3DVector3 &front, cS3DVector3 &rear, float length, const cPathNodes_005591A0 &nodes);   // +0x2d8
	V4 V1 V1 V1
	virtual bool DoCollisionCheck_005591A0(cS3DVector3 &position, float &impact);           // +0x2f8
	V4 V1 V1
	virtual bool vfn_0x314_005591A0(cS3DVector3 &direction);                             // +0x314

	bool DoPlayerDriveTick(float elapsed);                                      // 0x00508C50

	char pad_0x004[0x40 - 4];
	cS3DVector3 position;               // +0x40
	cS3DVector3 destination;            // +0x4c
	cS3DVector3 direction;              // +0x58
	char pad_0x064[0x7c - 0x64];
	float length;                       // +0x7c
	char pad_0x080[0x94 - 0x80];
	float actualSpeed;                  // +0x94
	char pad_0x098[0x1a0 - 0x98];
	cTimedValue currentSpeed;           // +0x1a0
	char pad_0x1b0[0x1ec - 0x1b0];
	cISC4NetworkOccupant *tile;         // +0x1ec
	cSC4PathInfo *pathInfo;             // +0x1f0
	uint32_t pathKey;                   // +0x1f4
	cPathPoints_005591A0 *path;                  // +0x1f8
	int segment;                        // +0x1fc
	char pad_0x200[0x260 - 0x200];
	float distance;                     // +0x260
	cS3DVector3 front;                  // +0x264
	cS3DVector3 heading;                // +0x270
	cPathNodes_005591A0 trail;                   // +0x27c
	char pad_0x2a4[0x2bc - 0x2a4];
	cS3DVector3 rear;                   // +0x2bc
	char pad_0x2c8[0x2f4 - 0x2c8];
	float overspeed;                    // +0x2f4
	bool isOverspeed;                   // +0x2f8
};
class cSC4Vehicle_005591A0 : public cSC4Automaton
{
public:
	void Crash_005591A0(cS3DVector3 position, float impact, cPlayerDriveState_005591A0 *state, cDriveParameters_005591A0 *parameters);   // 0x0055F7B0
};
class cSC4Train_005591A0 : public cSC4Vehicle_005591A0
{
public:
	bool DoPlayerDriveTick(float elapsed);
	void PlayerDriveCheckForDerail_005591A0();                                                          // 0x00557680
};

#pragma code_seg(".text$005591A0")
bool cSC4Train_005591A0::DoPlayerDriveTick(float elapsed)
{
	cS3DVector3 oldPosition = position;
	bool result = cSC4Automaton::DoPlayerDriveTick(elapsed);
	if (result)
	{
		cPlayerDriveState_005591A0 *state = GetState();
		cDriveParameters_005591A0 *parameters = 0;
		cSC4OccupantGroupTemplate *group = GetAutomataGroup();
		if (group)
		{
			// cSC4OccupantGroupTemplate::GetPlayerDriveParams (0x0046B4A0) written out once. Two variables, as found by 68656c6c
			// (note of 2027-01-01): the block below works with drive (edi), parameters stays in its stack slot for the crash check.
			cDriveParameters_005591A0 *drive = group->driveParameters;
			if (drive)
				parameters = drive;
			else if (group->groupTemplate)
				parameters = drive = group->groupTemplate->GetPlayerDriveParams();
			else
			{
				// codegen-only: the binary stores the constant 0 here (0x00559272), a null pointer. That it is written as a float
				// zero is a guess without trace in the binary: with a pointer or integer 0, cl shares it with the 0 at the
				// declaration and keeps it in ebp, which the binary does not do.
				*(float *)&parameters = 0.0f;
			}
			if (drive)
			{
				if (state->field_0x60 > drive->field_0x5c)
					return true;
				state->targetSpeed = Clamp_005591A0(state->throttle * elapsed + state->targetSpeed, 0.0f, drive->maximumSpeed);
				if (!(currentSpeed.GetCurrent() >= drive->maximumSpeed) && !isOverspeed)
				{
					overspeed = 0.0f;
					isOverspeed = false;
				}
				else if (overspeed > 0.0f && state->backward > 0.0f)
				{
					overspeed = 0.0f;
					isOverspeed = false;
					state->targetSpeed = Clamp_005591A0(state->throttle * elapsed + drive->maximumSpeed, 0.0f, drive->maximumSpeed);
				}
				else
				{
					isOverspeed = true;
					overspeed += elapsed;
					static float noise = drive->maximumSpeed * 0.1f;
					float range = overspeed / drive->overspeedTime * noise;
					float variation = DAT_00b21d78_005591A0.RandomDoubleRangeUniform(-range, range);
					float maximumSpeed = drive->maximumSpeed;
					state->targetSpeed = maximumSpeed - maximumSpeed * 0.1f + variation;
				}
				float halfTime = drive->overspeedTime * 0.5f;
				// codegen-only: the binary joins both arms on the x87 stack (0x005593DE loads a float zero) and stores one float after them:
				// a double value that is converted; with a float for both the zero arm is a plain store (tested)
				double ratio = halfTime > 0.0f ? overspeed / halfTime : 0.0f;
				float pitch = (float)ratio;
				GetSoundPlayer_005591A0()->SetPitch(pitch);
				if (overspeed == 0.0f)
				{
					float newSpeed = currentSpeed.GetCurrent();
					if (newSpeed < state->targetSpeed)
					{
						newSpeed += elapsed * drive->acceleration;
						newSpeed = Clamp_005591A0(newSpeed, 0.0f, state->targetSpeed);
					}
					else if (newSpeed > state->targetSpeed)
					{
						newSpeed -= elapsed * drive->deceleration;
						// the bounds are in this order in the binary as well
						newSpeed = Clamp_005591A0(newSpeed, state->targetSpeed, 0.0f);
					}
					currentSpeed.Set(newSpeed, 0.0f);
				}
			}

		}
		uint32_t key = pathKey;
		cSC4PathInfo *paths = pathInfo;
		cISC4NetworkOccupant *occupant = tile;
		bool switched = false;
		if (state->switchTrack)
		{
			for (uint32_t i = 0; i < GetDesiredLookaheadCount_005591A0(); ++i)
			{
				if (!paths || !occupant)
					break;
				int side = (key >> 24) & 0xf;
				const cPathPoints_005591A0 *points = paths->GetPath(key, 0);
				if (!points)
					break;
				cS3DVector3 end = points->back();
				cNetworkTileInfo_005591A0 *neighbor = DAT_00b43d54_005591A0->GetTileInfoAtNeighborEdge(occupant, (uint8_t)key, false, 0);
				if (neighbor)
				{
					cISC4NetworkOccupant *next = neighbor->occupant;
					if (!next)
						break;
					paths = next->GetPathInfo();
					bool stop = true;
					while (neighbor)
					{
						std::vector<uint32_t> keys = paths->GetPathsNearStartPoint(side, end, ((uint8_t)key + 2) % 4, 0xff, 4.0f);
						if (keys.size() > 1)
						{
							if (DAT_00b43d54_005591A0->GetTrainJunctionPath(next, ((uint8_t)key + 2) % 4) && DAT_00b43d54_005591A0->ToggleTrainJunction(next))
							{
								cSC4AudioSoundManager_005591A0 *audio = GetAudioSoundManager_005591A0();
								if (audio)
								{
									int sound = GenerateNewInstanceId_005591A0();
									audio->StartSound(0x8be8d9ac, sound);
									cS3DVector3 soundPosition_005591A0(DAT_00b22964_005591A0);
									next->AsOccupant()->GetPosition(soundPosition_005591A0);
									audio->SetSoundPosition(sound, soundPosition_005591A0.x, soundPosition_005591A0.y, soundPosition_005591A0.z);
								}
								switched = true;
							}
							key = keys.front();
							stop = switched;
							break;
						}
						else if (keys.size() == 1)
						{
							key = keys.front();
							stop = false;
							break;
						}
						neighbor = neighbor->next;
					}
					if (stop)
						break;
					occupant = next;
				}
			}
		}

		cS3DVector3 newDirection = direction;
		uint32_t steps = Ceiling_005591A0(currentSpeed.GetCurrent() * elapsed);
		if (steps < 1)
			steps = 1;
		else if (steps > 6)
			steps = 6;
		float newSpeed = currentSpeed.GetCurrent();
		float step = newSpeed * (elapsed / steps);
		cS3DVector3 newFront_005591A0(DAT_00b22964_005591A0);
		SetAutomataFlag(0x2000, false);
		for (uint32_t i = 0; i < steps; ++i)
		{
			if (!InterpolateAlongPath_005591A0(step, front, newFront_005591A0, segment, path, distance) && !vfn_0x314_005591A0(newDirection))
			{
				Remove(false);
				return true;
			}
			FindBackPosition_005591A0(newFront_005591A0, rear, length, trail);
			cS3DVector3 along = front - rear;
			if (along.Length() < 1e-05f)
			{
				along = heading;
				if (IsNear_005591A0(along, DAT_00b09a04_005591A0))
					return true;
				if (along.Length() < 1e-05f)
					return true;
			}
			destination = newFront_005591A0 - along * 0.5f;
			along *= DAT_00b0a090_005591A0 / along.Length();
			MoveTo(destination, along);
			heading = along;
			front = newFront_005591A0;
			SetAutomataFlag(0x20, false);
			state->rear = rear;
			state->rearDirection = along;
			state->frontDirection = along;
			cS3DVector3 hitPosition_005591A0(DAT_00b22964_005591A0);
			float impact = 1.0f;
			if (DoCollisionCheck_005591A0(hitPosition_005591A0, impact))
			{
				if (parameters)
					Crash_005591A0(hitPosition_005591A0, impact, state, parameters);
				break;
			}
		}

		if (state->headlight)
		{
			cS3DTransform transform(DAT_00b22964_005591A0);
			transform.SetPosition(position);
			state->headlight->SetSourceTransform(&transform);
		}
		if (state->follow)
		{
			cFollowState_005591A0 *follow = *state->follow;
			follow->position = cS3DVector2(position.x, position.z);
			follow->heading = -(float)atan2(direction.x, direction.z);
			follow->height = follow->heightOffset + position.y;
			follow->velocity.Set(newSpeed * direction.x * 1000.0f, newSpeed * direction.z * 1000.0f);
		}
		PlayerDriveCheckForDerail_005591A0();
	}
	actualSpeed = (position - oldPosition).Length() / elapsed;
	return result;
}
#pragma code_seg()
