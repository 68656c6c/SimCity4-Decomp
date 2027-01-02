#include <math.h>
#include "cSC4Airplane.h"
#pragma intrinsic(sqrt)
extern const float g_one_b098f4_004FD600;
extern const float g_minTurn_b0992c_004FD600;
extern const float g_done_b09930_004FD600;
__forceinline void Normalize_004FD600(cS3DVector3 &vector)
{
	float inv = g_one_b098f4_004FD600 / (float)sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
	vector.x *= inv;
	vector.y *= inv;
	vector.z *= inv;
}
__forceinline cS3DVector3 Cross_004FD600(const cS3DVector3 &a, const cS3DVector3 &b)
{
    return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
__forceinline float Clamp_004FD600(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
__forceinline const float &Min_004FD600(const float &a, const float &b) { return b < a ? b : a; }
// Moves a control towards its target by at most "limit" (0x004FD600; the binary expands it at four of the calls below).
#pragma code_seg(".text$004FD600")
static void StepTowards(float *control, float target, float limit)
{
	float low = -limit;
	float change = target - *control;
	float step;
	if (change < low)
		step = low;
	else if (change > limit)
		step = limit;
	else
		step = change;
	*control += step;
}
#pragma code_seg()
#pragma code_seg(".text$00500D50")
bool cSC4Airplane::AI_FollowVectorAndTurn(const cS3DVector3 &entry, const cS3DVector3 &corner, const cS3DVector3 &exit, float elapsed)
{
    cS3DVector3 entryLevel(entry.x, 0.0f, entry.z);
    Normalize_004FD600(entryLevel);
    cS3DVector3 target(corner);
    target.y = 0.0f;
    cS3DVector3 speed(velocity);
    speed.y = 0.0f;
    cS3DVector3 place(position);
    place.y = 0.0f;
    cS3DVector3 exitLevel(exit.x, 0.0f, exit.z);
    Normalize_004FD600(exitLevel);
    cS3DVector3 heading(direction.x, 0.0f, direction.z);
    Normalize_004FD600(heading);
    bool done = false;
    if (turnPhase == 0)
    {
        float turnAngle = (float)acos(Clamp_004FD600(entryLevel.Dot(exitLevel), -1.0f, 1.0f));
        const float maxTime = 5.0f;
        float timeToCorner = heading.Dot(target - place) / speed.Length();
        float timeToTurn = turnAngle / turnRate * 2.0f;
        if (timeToCorner < Min_004FD600(timeToTurn, maxTime))
            turnPhase = 1;
        else
            AI_FollowRay(corner, entry, elapsed);
    }
    if (turnPhase == 1)
    {
        cS3DVector3 turn = Cross_004FD600(exitLevel, heading);
        float angle = (float)acos(Clamp_004FD600(exitLevel.Dot(heading), -1.0f, 1.0f));
        if (angle > g_minTurn_b0992c_004FD600)
            StepTowards(&controls.roll, turn.y, elapsed * rollRate);
        float limit = elapsed * yawRate;
        controls.yaw += Clamp_004FD600(turn.y - controls.yaw, -limit, limit);
        if (angle < g_done_b09930_004FD600)
        {
            turnPhase = 2;
            done = true;
        }
    }
    if (turnPhase == 2)
    {
        AI_FollowRay(corner, exit, elapsed);
        return true;
    }
    return done;
}
#pragma code_seg()
// cSC4Airplane: steers towards the approach altitude. Returns 0 when the altitude is reached, 1 while climbing, -1 while descending.
#pragma intrinsic(fabs)
inline float Clamp(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }

#pragma code_seg(".text$004FD8A0")
int32_t cSC4Airplane::AI_ApproachAltitude(float altitude, bool flapsDown, float elapsed)
{
	int32_t direction;
	StepTowards(&controls.flaps, static_cast<float>(flapsDown != 0), elapsed * throttleRate);
	StepTowards(&controls.trim, 0.0f, elapsed * trimRate);
	float difference = altitude - position.y;
	if (fabs(difference) < 5.0f)
	{
		if (velocity.y < -0.5f)
		{
			if (controls.pitch < maxTrim)
				StepTowards(&controls.pitch, maxTrim, elapsed * pitchUpRate * 0.1f);
		}
		else if (velocity.y > 0.5f)
		{
			if (controls.pitch > -maxTrim)
				StepTowards(&controls.pitch, -maxTrim, elapsed * pitchUpRate * 0.1f);
		}
		StepTowards(&controls.throttle, flapsDown ? approachThrottle : 1.0f, elapsed * throttleRate);
		direction = 0;
	}
	else if (difference > 0.0f)
	{
		StepTowards(&controls.pitch, 1.0f, elapsed * pitchUpRate * 0.1f);
		StepTowards(&controls.throttle, flapsDown ? approachThrottle * 2.0f : 1.0f, elapsed * throttleRate);
		direction = 1;
	}
	else if (difference > -5.0f)
	{
		StepTowards(&controls.pitch, approachPitch, elapsed * pitchUpRate);
		StepTowards(&controls.throttle, approachThrottle, elapsed * throttleRate);
		direction = -1;
	}
	else
	{
		StepTowards(&controls.pitch, -1.0f, elapsed * pitchUpRate * 0.1f);
		StepTowards(&controls.throttle, approachThrottle, elapsed * throttleRate);
		direction = -1;
	}
	controls.pitch = Clamp(controls.pitch, -1.0f, 1.0f);
	controls.roll = Clamp(controls.roll, -1.0f, 1.0f);
	controls.yaw = Clamp(controls.yaw, -1.0f, 1.0f);
	controls.throttle = Clamp(controls.throttle, airplaneState >= kStateTakingOff ? minFlightThrottle : -1.0f, 1.0f);
	controls.flaps = Clamp(controls.flaps, 0.0f, 1.0f);
	controls.trim = Clamp(controls.trim, -maxTrim, maxTrim);
	return direction;
}
#pragma code_seg()
// cSC4Helicopter_005368B0: work the controls so that the helicopter flies along a vector (class shapes inferred; offsets from the asm).
#pragma intrinsic(sqrt, sin, cos, fabs)
extern float g_zero_b22898_005368B0;         // 0x00B22898
extern const float g_one_b09b34_005368B0;    // 0x00B09B34 (1.0f)
extern const float kSlowSpeed_005368B0;   // 0x00A84D28 (5.0f); the two functions above read their own copy at 0x00A94D44
inline float Length(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
// codegen-only: __forceinline only where a plain inline function stays a call (each tested alone in this source); the original expands them
struct cS3DVector3_005368B0
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_005368B0() : x(g_zero_b22898_005368B0), y(g_zero_b22898_005368B0), z(g_zero_b22898_005368B0) {}
	cS3DVector3_005368B0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_005368B0(const cS3DVector3_005368B0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005368B0 &operator=(const cS3DVector3_005368B0 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	cS3DVector3_005368B0 operator*(float s) const { return cS3DVector3_005368B0(x * s, y * s, z * s); }
	// a loop over the components, as in the matched 00535560 of the same class
	cS3DVector3_005368B0 &operator*=(float s) { for (int i = 0; i < 3; ++i) (*this)[i] *= s; return *this; }
	float Dot_005368B0(const cS3DVector3_005368B0 &o) const { return x * o[0] + y * o[1] + z * o[2]; }
	cS3DVector3_005368B0 Cross(const cS3DVector3_005368B0 &o) const { return cS3DVector3_005368B0(y * o[2] - z * o[1], z * o[0] - x * o[2], x * o[1] - y * o[0]); }
	float Length() const { return (float)sqrt(x * x + (y * y + z * z)); }
	void Normalize()
	{
		float inverse = g_one_b09b34_005368B0 / Length();
		x *= inverse;
		y *= inverse;
		z *= inverse;
	}
};
inline float ToRadians_005368B0(float tenths) { return (float)(tenths * 0.0017453292f); }
// layout as in the matched 00535560
struct cS3DQuaternion_005368B0
{
	cS3DVector3_005368B0 axis;
	float w;
	// by value: the binary squares a copy of the component (fld st(0); fmulp, and fst [mem]; fmul [mem] for z)
	float operator[](int i) const { return (&axis.x)[i]; }
	// turn around an axis
	void SetRotation(const cS3DVector3_005368B0 &a, float angle)
	{
		float half = angle * 0.5f;   // sinf and cosf as in the matched 005EE800
		float sine = sinf(half);
		float cosine = cosf(half);
		w = cosine;
		axis = a;
		axis *= sine;
	}
	void Normalize()
	{
		float inverse = 1.0f / (float)sqrt(axis.x * axis.x + (axis.y * axis.y + (axis.z * axis.z + w * w)));
		w *= inverse;
		axis *= inverse;
	}
};
inline float Dot_005368B0(const cS3DVector3_005368B0 &a, const cS3DVector3_005368B0 &b) { return a.x * b.x + (a.y * b.y + a.z * b.z); }
// layout and identity as in the matched 005AE6E0 and 00569E70
struct cS3DMatrix3_005368B0
{
	cS3DVector3_005368B0 rows[3];
	__forceinline cS3DMatrix3_005368B0() {}
	void SetColumn(int i, const cS3DVector3_005368B0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3_005368B0(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3_005368B0(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3_005368B0(0.0f, 0.0f, 1.0f));
	}
	cS3DVector3_005368B0 operator*(const cS3DVector3_005368B0 &v) const { return cS3DVector3_005368B0(::Dot_005368B0(rows[0], v), ::Dot_005368B0(rows[1], v), ::Dot_005368B0(rows[2], v)); }

	// the original adds the products of x and z first and the one of y last (0x00536C6A, 0x00536C75)
	cS3DVector3_005368B0 TransposedMultiply(const cS3DVector3_005368B0 &v) const
	{
		return cS3DVector3_005368B0(rows[1].x * v[1] + (rows[0].x * v[0] + rows[2].x * v[2]),
		                   rows[1].y * v[1] + (rows[0].y * v[0] + rows[2].y * v[2]),
		                   rows[1].z * v[1] + (rows[0].z * v[0] + rows[2].z * v[2]));
	}
	__forceinline void SetRotation(const cS3DQuaternion_005368B0 &q)
	{
		float xx = q[0] * q[0] * 2.0f;
		float xy = q[1] * q[0] * 2.0f;
		float xz = q[2] * q[0] * 2.0f;
		float xw = q[3] * q[0] * 2.0f;
		float yy = q[1] * q[1] * 2.0f;
		float yz = q[2] * q[1] * 2.0f;
		float yw = q[3] * q[1] * 2.0f;
		float zz = q[2] * q[2] * 2.0f;
		float zw = q[3] * q[2] * 2.0f;
		rows[0].x = 1.0f - (yy + zz); rows[0].y = xy - zw; rows[0].z = xz + yw;
		rows[1].x = xy + zw; rows[1].y = 1.0f - (xx + zz); rows[1].z = yz - xw;
		rows[2].x = xz - yw; rows[2].y = yz + xw; rows[2].z = 1.0f - (xx + yy);
	}
};
struct cS3DTransform_005368B0
{
	unsigned char changeCount; // +0x0
	unsigned char flags;      // +0x1: 1 = moved, 2 = scaled, 4 = rotated
	cS3DMatrix3_005368B0 rotation;         // +0x4
	cS3DVector3_005368B0 position;     // +0x28
	float scale;              // +0x34
	__forceinline cS3DTransform_005368B0()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position = cS3DVector3_005368B0(0.0f, 0.0f, 0.0f);
		flags = 0;
		changeCount = 0;
	}

	__forceinline void SetRotation(const cS3DQuaternion_005368B0 &q) { rotation.SetRotation(q); flags |= 4; ++changeCount; }
	__forceinline cS3DVector3_005368B0 InverseRotate(const cS3DVector3_005368B0 &v) const { return rotation.TransposedMultiply(v) * (g_one_b09b34_005368B0 / scale); }
};
struct FlightPose_005368B0
{
	char pad_0x0[0x24];
	cS3DTransform_005368B0 transform;  // +0x24
};
struct FlightParameters_005368B0
{
	char pad_0x0[0xc];
	float maxRoll;       // +0xc
	char pad_0x10[4];
	float maxPitch;        // +0x14
	char pad_0x18[4];
	float pitchGain;         // +0x1c
	char pad_0x20[4];
	float rollGain;        // +0x24
};
struct FlightBody_005368B0
{
	FlightParameters_005368B0 *parameters;   // +0x0
	int state;                      // +0x4
	char pad_0x8[0x94 - 0x8];
	FlightPose_005368B0 *pose;               // +0x94
	char pad_0x98[0xd0 - 0x98];
	cS3DVector3_005368B0 velocity;           // +0xd0
	char pad_0xdc[0xe8 - 0xdc];
	float heading;                  // +0xe8, degrees * 10
	char pad_0xec[0x104 - 0xec];
	float roll;                // +0x104
	char pad_0x108[4];
	float pitch;                 // +0x10c
	char pad_0x110[0x1c8 - 0x110];
	float field_0x1c8;                // +0x1c8
};
struct Rotor_005368B0
{
	float roll;                    // +0x0
	float pitch;               // +0x4
	char pad_0x8[4];
	float yaw;                      // +0xc
};
// Moves a control towards its target by at most "limit" (0x004FD600; the binary expands it at three of the six calls below).
#pragma code_seg()
struct cSC4Helicopter_005368B0
{
	char pad_0x0[0x58];
	cS3DVector3_005368B0 direction;      // +0x58
	char pad_0x64[0x254 - 0x64];
	FlightBody_005368B0 *body;           // +0x254
	Rotor_005368B0 *rotor;               // +0x258
	__forceinline void ApplyControls(float roll, float pitch);
	void AI_FollowVector(const cS3DVector3_005368B0 &toGoal, float time, float dt);
};
void cSC4Helicopter_005368B0::ApplyControls(float roll, float pitch)
{
	FlightParameters_005368B0 *parameters = body->parameters;
	body->pitch = Clamp_004FD600(body->field_0x1c8 * parameters->pitchGain * pitch * 0.025f, -parameters->maxPitch, parameters->maxPitch);
	body->roll = Clamp_004FD600(roll * parameters->rollGain * 0.025f, -parameters->maxRoll, parameters->maxRoll);
}
#pragma code_seg(".text$005368B0")
void cSC4Helicopter_005368B0::AI_FollowVector(const cS3DVector3_005368B0 &toGoal, float time, float dt)
{
	float roll = 0.0f;
	float pitch = 0.0f;
	float yaw = 0.0f;
	float distance = Length(toGoal[0], toGoal[1], toGoal[2]);
	if (distance > 0.0f)
	{
		cS3DVector3_005368B0 goal(toGoal[0], 0.0f, toGoal[2]);
		goal.Normalize();
		cS3DQuaternion_005368B0 turn;
		turn.SetRotation(cS3DVector3_005368B0(0.0f, 1.0f, 0.0f), ToRadians_005368B0(body->heading) * 0.5f);
		turn.Normalize();
		cS3DTransform_005368B0 transform;
		transform.SetRotation(turn);
		cS3DVector3_005368B0 forward = direction;
		forward = transform.rotation * forward;
		forward *= transform.scale;
		forward[1] = 0.0f;
		forward.Normalize();
		float cosine = forward.Dot_005368B0(goal);
		cS3DVector3_005368B0 side = forward.Cross(goal);
		float sine = side.Length();
		cS3DVector3_005368B0 motion = body->velocity * 0.3f;
		motion[1] = 0.0f;
		float speed = motion.Length();
		if (speed > 0.0f)
			motion.Normalize();
		float forwardSpeed = motion.Dot_005368B0(forward) * speed;
		if ((float)fabs(motion.Dot_005368B0(goal)) < 0.4f && speed > 2.0f)
		{
			// same steps as in the matched 00535180 (AI_ControlMaintainPositionXZ), with a target for the yaw control
			FlightBody_005368B0 *state = body;
			cS3DVector3_005368B0 drift(state->velocity.x * 0.3f, 0.0f, state->velocity.z * 0.3f);
			drift = state->pose->transform.InverseRotate(drift);
			Rotor_005368B0 *current = rotor;
			float newRoll = current->roll;
			StepTowards(&newRoll, drift[0] * 10.0f, dt * 100.0f);
			float newPitch = -current->pitch;
			StepTowards(&newPitch, drift[2] * -10.0f, dt * 100.0f);
			float newYaw = current->yaw;
			StepTowards(&newYaw, drift[0] * -1.0f, dt * 100.0f);
			rotor->roll = newRoll;
			rotor->pitch = -newPitch;
			rotor->yaw = newYaw;
			ApplyControls(newRoll, newPitch);
			return;
		}
		if (side[1] > 0.0f)
		{
			if (cosine > 0.0f)
			{
				roll = sine * -10.0f;
				yaw = sine * 20.0f;
			}
			else
			{
				roll = -10.0f;
				yaw = 20.0f;
			}
		}
		else
		{
			if (cosine > 0.0f)
			{
				roll = sine * 10.0f;
				yaw = sine * -20.0f;
			}
			else
			{
				roll = 10.0f;
				yaw = -20.0f;
			}
		}
		if (cosine > 0.0f || speed < kSlowSpeed_005368B0)
		{
			// both limits are computed before the value in the binary (slots 0x10 and 0x18)
			float highPitch = (1.0f - sine) * 50.0f;
			float lowPitch = forwardSpeed * -10.0f;
			pitch = (distance / time - forwardSpeed) * 0.2f - rotor->pitch;
			pitch = Clamp_004FD600(pitch, lowPitch, highPitch);
			pitch = Clamp_004FD600(pitch, -100.0f, 100.0f);
		}
		else if (forwardSpeed > kSlowSpeed_005368B0)
			pitch = Clamp_004FD600(forwardSpeed * -10.0f, -100.0f, 100.0f);
	}
	Rotor_005368B0 *current = rotor;
	float newRoll = current->roll;
	StepTowards(&newRoll, roll, dt * 100.0f);
	float newPitch = -current->pitch;
	StepTowards(&newPitch, pitch, dt * 100.0f);
	float newYaw = current->yaw;
	StepTowards(&newYaw, yaw, dt * 100.0f);
	rotor->roll = newRoll;
	rotor->pitch = -newPitch;
	rotor->yaw = Clamp_004FD600(newYaw, -100.0f, 100.0f);
	ApplyControls(newRoll, newPitch);
}
#pragma code_seg()
