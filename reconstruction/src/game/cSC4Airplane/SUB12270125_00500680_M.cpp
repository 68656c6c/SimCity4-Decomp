// cSC4Airplane: the landing approach. AI_FollowRay and GetBaseAltitude stand in this file because cl keeps floats on the x87
// stack across their calls in AI_Land only when it has seen their bodies.
#include <math.h>
#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#pragma intrinsic(sqrt, fabs, acos)
extern const float g_done_b09930_00503030;
extern const float DAT_00b098f4_00503030;                      // 1.0f
extern float DAT_00b21b00_00503030;                            // the value of an unset coordinate
// codegen-only: the __forceinline marks here (Normalize, operators, Clamp, Lerp); the binary has them expanded, without a mark cl calls them (each tested alone)
struct cS3DVector3
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3() {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	__forceinline void Normalize()
	{
		float scale = DAT_00b098f4_00503030 / (float)sqrt(x * x + y * y + z * z);
		(*this)[0] *= scale;
		(*this)[1] *= scale;
		(*this)[2] *= scale;
	}
	float Dot(const cS3DVector3 &o) const { return x * o.x + y * o.y + z * o.z; }
};
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline cS3DVector3 operator+(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x + b.x, a.y + b.y, a.z + b.z); }
__forceinline cS3DVector3 operator-(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x - b.x, a.y - b.y, a.z - b.z); }
__forceinline cS3DVector3 operator*(const cS3DVector3 &a, float s) { return cS3DVector3(a[0] * s, a[1] * s, a[2] * s); }
struct cS3DVector2 {
    float x, y;
    cS3DVector2() {}
    cS3DVector2(const float &x_, const float &y_) : x(x_), y(y_) {}
    float Length() const { return (float)sqrt(x * x + y * y); }
    void Normalize()
    {
        float scale = DAT_00b098f4_00503030 / Length();
        x *= scale;
        y *= scale;
    }
};
inline cS3DVector3 Cross_00503030(const cS3DVector3 &a, const cS3DVector3 &b)
{
    return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
__forceinline float Clamp_00503030(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
template <class T> inline const T &Min_00503030(const T &a, const T &b) { return b < a ? b : a; }
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> __forceinline T Lerp_00503030(const T &from, const T &to, float t) { return to * t + from * (1.0f - t); }
float __cdecl PointDistanceToRay_00503030(const cS3DVector3 &point, const cS3DVector3 &origin, const cS3DVector3 &direction);   // 0x005D71F0
float __cdecl PointSideOfRay2D_00503030(const cS3DVector2 &point, const cS3DVector2 &origin, const cS3DVector2 &direction);    // 0x005D6890
extern cISC4EffectsManager *DAT_00b43d1c_00503030;
extern cISTETerrain *DAT_00b43cf4_00503030;
struct cSC4Airplane
{
	enum { kLandStart, kLandToFirstCorner, kLandPattern, kLandFinal, kLandTaxi };
	char pad_0x000[0x40];
	cS3DVector3 position;                             // +0x40
	char pad_0x04c[0x58 - 0x4c];
	cS3DVector3 forward;                              // +0x58
	char pad_0x064[0x1ec - 0x64];
	int state;                                        // +0x1ec, above 1 in the air
	char pad_0x1f0[4];
	float yawRate, rollRate;                          // +0x1f4
	char pad_0x1fc[0x234 - 0x1fc];
	cS3DVector3 velocity;                             // +0x234
	char pad_0x240[0x2a8 - 0x240];
	int field_0x2a8;
	int landState;                                    // +0x2ac
	cS3DVector3 landStart;                            // +0x2b0
	cS3DVector3 approach[4];                          // +0x2bc
	int approachCorner;                               // +0x2ec
	cS3DVector3 runwayEnd;                            // +0x2f0
	int turnState;                                    // +0x2fc
	char pad_0x300[8];
	float maxYawAcceleration;                         // +0x308
	char pad_0x30c[0x328 - 0x30c];
	float maxRollAcceleration;                        // +0x328
	char pad_0x32c[0x34c - 0x32c];
	cS3DVector3 parkingPosition;                      // +0x34c
	void SetAirplaneState(int newState);                                       // 0x004FCEF0
	__declspec(noinline) float GetBaseAltitude();                              // 0x004FD750
	int AI_ApproachAltitude(float altitude, bool flapsDown, float dt);         // 0x004FD8A0
	bool AI_Stop(float dt);                                                    // 0x004FDCF0
	void PickApproachBox(cS3DVector3 *runwayStart, cS3DVector3 *runwayEnd);   // 0x005000B0
	bool AI_TurnToVector(const cS3DVector3 &direction, float dt);              // 0x005004A0
	int AI_FollowRay(const cS3DVector3 &origin, const cS3DVector3 &direction, float dt);  // 0x00500680
	void AI_Taxi(const cS3DVector3 &point, float dt);                      // 0x00500980
	bool AI_FollowVectorAndTurn(const cS3DVector3 &direction, const cS3DVector3 &corner, const cS3DVector3 &exitDirection, float dt);   // 0x00500D50
	void PickRunwayDirection(const cS3DVector3 &place, cS3DVector3 &runwayStart, cS3DVector3 &runwayEnd, bool landing);                  // 0x00502520
	bool AI_Land(float dt);
};
#pragma code_seg(".text$004FD750")
float cSC4Airplane::GetBaseAltitude()
{
	cISTETerrain *terrain = DAT_00b43cf4_00503030;
	float a = DAT_00b43d1c_00503030->GetTallestBuildingAltitude();
	float b = terrain->MaxHeight();
	return Max(b, a);
}
#pragma code_seg()
#pragma code_seg(".text$00500680")
int cSC4Airplane::AI_FollowRay(const cS3DVector3 &origin, const cS3DVector3 &direction, float dt)
{
	cS3DVector3 target(direction.x, 0.0f, direction.z);
	target.Normalize();
	cS3DVector3 rayOrigin(origin.x, 0.0f, origin.z);
	cS3DVector3 place(position.x, 0.0f, position.z);
	cS3DVector2 place2(position.x, position.z);
	cS3DVector2 rayOrigin2(origin.x, origin.z);
	cS3DVector3 heading(forward.x, 0.0f, forward.z);
	heading.Normalize();
	cS3DVector2 target2(direction.x, direction.z);
	target2.Normalize();
	float distance = PointDistanceToRay_00503030(place, rayOrigin, target);
	float side = (float)(PointSideOfRay2D_00503030(place2, rayOrigin2, target2) > 0.0f ? 1 : -1);
	float strength = Clamp_00503030(distance * 0.01f, 0.0f, 1.0f);
	float limit = dt * maxYawAcceleration;
	yawRate += Clamp_00503030(strength * side - yawRate, -limit, limit);
	cS3DVector3 turn = Cross_00503030(target, heading);
	float cosine = Clamp_00503030(target.Dot(heading), -1.0f, 1.0f);
	float angle = acosf(cosine);
	float roll = (turn.y > 0.0f ? 1.0f - cosine : cosine - 1.0f) * 0.5f;
	roll *= 3.0f;
	if (distance > 5.0f)
		roll += side * distance * 0.001f;
	float rollLimit = dt * maxRollAcceleration;
	rollRate += Clamp_00503030(roll - rollRate, -rollLimit, rollLimit);
	if (distance < 5.0f && angle < g_done_b09930_00503030)
		return 1;
	return 0;
}
#pragma code_seg()
#pragma code_seg(".text$00503030")
bool cSC4Airplane::AI_Land(float dt)
{
	cS3DVector3 flown;
	cS3DVector3 leg;
	cS3DVector3 direction;
	switch (landState)
	{
	case kLandStart:
		field_0x2a8 = 0;
		if (state > 1)
		{
			landStart = position;
			cS3DVector3 runwayBegin(DAT_00b21b00_00503030, DAT_00b21b00_00503030, DAT_00b21b00_00503030);
			cS3DVector3 runwayFinish(DAT_00b21b00_00503030, DAT_00b21b00_00503030, DAT_00b21b00_00503030);
			PickRunwayDirection(parkingPosition, runwayBegin, runwayFinish, true);
			PickApproachBox(&runwayBegin, &runwayFinish);
			approachCorner = 0;
			turnState = 0;
			landState = kLandToFirstCorner;
		}
		else
		{
			landState = kLandTaxi;
		}
		break;
	case kLandToFirstCorner:
	{
		leg = approach[1] - approach[0];
		cS3DVector3 before = approach[0] - leg;
		cS3DVector3 fromStart = approach[0] - landStart;
		float ahead = Dot(approach[0] - position, leg);
		bool passed = false;
		if (ahead < 0.0f)
			passed = true;
		// the binary builds the direction in place in one of these two vectors and passes its address
		cS3DVector3 *direction;
		if (fromStart.Length() < 200.0f)
			passed = true;
		if (passed)
		{
			fromStart.x = before.x - landStart.x;
			fromStart.y = before.y - landStart.y;
			fromStart.z = before.z - landStart.z;
			// Both branches write into one of the two finished vectors, found by trial; the binary shows the same stack slots.
			direction = &fromStart;
		}
		else
		{
			before.x = approach[0].x - landStart.x;
			before.y = approach[0].y - landStart.y;
			before.z = approach[0].z - landStart.z;
			direction = &before;
		}
		bool turned = AI_TurnToVector(*direction, dt);
		AI_ApproachAltitude(approach[0].y, false, dt);
		if (turned && ahead > 0.0f)
		{
			landState = kLandPattern;
			turnState = 0;
		}
		break;
	}
	case kLandPattern:
	{
		int current = approachCorner;
		int next = current == 3 ? 0 : current + 1;
		{
			cS3DVector3 corner;
			corner = approach[current];
			cS3DVector3 toCorner = approach[current] - position;
			cS3DVector3 nextLeg = approach[next] - approach[current];
			if (AI_FollowVectorAndTurn(toCorner, corner, nextLeg, dt))
			{
				approachCorner = next;
				turnState = 0;
			}
		}
		float high = approach[0].y;
		float low = approach[2].y;
		if (!AI_ApproachAltitude(Max(low, Min_00503030(high, GetBaseAltitude())), false, dt))
			landState = kLandFinal;
		break;
	}
	case kLandFinal:
	{
		int current = approachCorner;
		int previous = 3;
		if (current)
			previous = current - 1;
		int next = current == 3 ? 0 : current + 1;
		flown = position - approach[previous];
		leg = approach[current] - approach[previous];
		float along = Clamp_00503030((float)sqrt(flown.x * flown.x + flown.z * flown.z) / (float)sqrt(leg.x * leg.x + leg.z * leg.z), 0.0f, 1.0f);
		float planned = Lerp_00503030(approach[current].y, approach[current].y, along);   // twice the same altitude, as in the binary
		float altitude = Min_00503030(planned - 5.0f, GetBaseAltitude());
		if (approachCorner < 3)
		{
			int index = approachCorner;
			{
				cS3DVector3 corner;
				corner = approach[index];
				cS3DVector3 toCorner = approach[index] - position;
				cS3DVector3 nextLeg = approach[next] - approach[index];
				if (AI_FollowVectorAndTurn(toCorner, corner, nextLeg, dt))
				{
					approachCorner = next;
					turnState = 0;
				}
			}
			float low = approach[2].y;
			AI_ApproachAltitude(Max(low, altitude), true, dt);
		}
		else
		{
			cS3DVector3 corner;
			corner = approach[approachCorner];
			{
				cS3DVector3 runway = runwayEnd - approach[3];
				AI_FollowRay(corner, runway, dt);
			}
			AI_ApproachAltitude(altitude, true, dt);
			if (Dot(approach[3] - position, velocity) > 0.0f)
			{
				float blend = Clamp_00503030(Clamp_00503030(along + along - 1.0f, 0.0f, 1.0f) * dt, 0.0f, 1.0f);
				{
					cS3DVector3 target = Lerp_00503030(approach[2], approach[3], along);
					target.y = altitude;
					position = Lerp_00503030(position, target, blend);
				}
				direction[0] = runwayEnd[0] - approach[3][0];
				direction[1] = runwayEnd[1] - approach[3][1];
				direction[2] = runwayEnd[2] - approach[3][2];
				direction.Normalize();
				forward = Lerp_00503030(forward, direction, blend);
				forward.Normalize();
				direction = cS3DVector3(forward.x, 0.0f, forward.z);
				direction.Normalize();
				float speed = Dot(direction, velocity);
				cS3DVector3 alongRunway = direction * speed;
				velocity.x = alongRunway.x;
				velocity.z = alongRunway.z;
			}
			if (Dot(runwayEnd - position, velocity) < 0.0f && Dot(approach[3] - position, velocity) < 0.0f)
				landState = kLandStart;
		}
		if (state <= 1)
			landState = kLandTaxi;
		break;
	}
	case kLandTaxi:
	{
		if (state > 1)
			SetAirplaneState(1);
		if (velocity.Length() > 10.0f)
		{
			AI_Stop(dt);
			return false;
		}
		{
			cS3DVector3 toParking = parkingPosition - position;
			if (toParking.Length() < 5.0f)
			{
				if (AI_Stop(dt))
					return true;
				break;
			}
		}
		direction[0] = runwayEnd[0] - approach[3][0];
		direction[1] = runwayEnd[1] - approach[3][1];
		direction[2] = runwayEnd[2] - approach[3][2];
		{
			float length = (float)sqrt(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
			float scale = DAT_00b098f4_00503030 / length;
			direction[0] *= scale;
			direction[1] *= scale;
			direction[2] *= scale;
		}
		float along = Dot(parkingPosition - position, direction);
		if (fabsf(along) > 10.0f)
		{
			cS3DVector3 target = direction * along + position;
			AI_Taxi(target, dt);
		}
		else
			AI_Taxi(parkingPosition, dt);
		break;
	}
	}
	return false;
}
#pragma code_seg()
