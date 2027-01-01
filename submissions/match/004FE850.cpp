// flags: o2
// cSC4Airplane::ComputeForce: lift, weight, thrust and drag for a velocity and a heading (called by 004FF840,
// 004FFAE0, 004FFD80 and 00503CB0).
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, acos)

extern const float DAT_00b098f4;    // 1.0f

struct cS3DVector3;
inline cS3DVector3 operator*(const cS3DVector3 &v, const float &f);
struct cS3DVector3
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float & operator[](int i) const { return (&x)[i]; }
	cS3DVector3() {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3 &operator*=(const float &f) { x *= f; y *= f; z *= f; return *this; }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }

	float Length() const { return (float)sqrt(x * x + (y * y + z * z)); }
	void Normalize() { float length = Length(); *this *= DAT_00b098f4 / length; }
	cS3DVector3 Normalized() const { float length = Length(); return *this * (DAT_00b098f4 / length); }
};
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline cS3DVector3 operator*(const cS3DVector3 &v, const float & f) { return cS3DVector3(v.x * f, v.y * f, v.z * f); }
inline cS3DVector3 operator+(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x + b.x, a.y + b.y, a.z + b.z); }

// codegen-only: a second addition with a named result, used for one sum only; nothing in the binary shows it
inline cS3DVector3 AddNamed(const cS3DVector3 &a, const cS3DVector3 &b) { cS3DVector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
inline cS3DVector3 Cross(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
}
inline cS3DVector3 Normalized(const cS3DVector3 &v) { return v * (DAT_00b098f4 / v.Length()); }
struct cS3DMatrix3
{
	cS3DVector3 rows[3];
	cS3DMatrix3() {}
	__forceinline void SetRotation(const cS3DVector3 &q, float w)
	{
		float y2 = q.y * q.y, x2 = q.x * q.x, z2 = q.z * q.z;
		float yy = 2.0f * y2;
		float xx = 2.0f * x2;
		float zz = 2.0f * z2;
		rows[2].z = 1.0f - xx - yy;
		rows[1].y = 1.0f - xx - zz;
		rows[0].x = 1.0f - yy - zz;
		float xz = q.z * q.x * 2.0f;
		float xy = q.y * q.x * 2.0f;
		float xw = q.x * w * 2.0f;
		float yz = q.z * q.y * 2.0f;
		float yw = q.y * w * 2.0f;
		float zw = q.z * w * 2.0f;
		rows[0].y = xy + zw;
		rows[0].z = xz - yw;
		rows[1].x = xy - zw;
		rows[1].z = yz + xw;
		rows[2].x = yw + xz;
		rows[2].y = yz - xw;
	}
	__forceinline void SetAxisAngle(const cS3DVector3 &axis, float angle)
	{
		float half = angle * -0.5f;
		cS3DVector3 q = Normalized(axis);
		// codegen-only: the sine assigned inside the first product and half reused for the cosine, as in alfrothull's 004FE050 (#168)
		float sine;
		q.x = q.x * (sine = (float)sin(half));
		q.y = q.y * sine;
		q.z = q.z * sine;
		half = (float)cos(half);
		SetRotation(q, half);
	}
	void SetColumn(int i, const cS3DVector3 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
	}
};
inline cS3DVector3 operator*(const cS3DMatrix3 &a, const cS3DVector3 &v)
{
	cS3DVector3 result; for (int i = 0; i < 3; ++i) result[i] = Dot(a.rows[i], v); return result;
}
inline cS3DVector3 operator*(float f, const cS3DVector3 &v) { return cS3DVector3(f * v.x, f * v.y, f * v.z); }
// members as in 005CBE10
// codegen-only: __forceinline on both SetRotation and on SetAxisAngle; the binary expands them. Each was compiled alone as
// a plain inline function: cl then leaves a call (measured on the earlier draft: 0.59 to 0.67 instead of 0.13).
struct cS3DTransform
{
	enum { kHasPosition = 1, kHasScale = 2, kHasRotation = 4 };
	unsigned char changeCount;
	unsigned char flags;
	cS3DMatrix3 rotation;    // +0x04
	cS3DVector3 position;    // +0x28
	float scale;             // +0x34
	cS3DTransform() { SetIdentity(); }
	void SetIdentity()
	{
		// codegen-only: each component of the position next to its column, as in 0054B7C0 (#168)
		position.x = 0.0f;
		rotation.SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		position.y = 0.0f;
		rotation.SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		position.z = 0.0f;
		rotation.SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
		scale = 1.0f;
		flags = 0;
		changeCount = 0;
	}
	__forceinline void SetAxisAngle(const cS3DVector3 &axis, float angle)
	{
		flags |= kHasRotation;
		rotation.SetAxisAngle(axis, angle);
		++changeCount;
	}
};

// the cosine that belongs to a sine; the sine is squared from the x87 stack in the binary (0x004FF11C)
inline float CosineOf(float sine) { float square = sine * sine; return (float)sqrt(1.0f - square); }
// cosine and sine of the climb angle of a direction
struct cS3DVector2
{
	float x, y;
	cS3DVector2(const float &ax, const float &ay) : x(ax), y(ay) {}
};
inline float Dot(const cS3DVector2 &a, const cS3DVector2 &b) { return a.x * b.x + a.y * b.y; }
inline float Clamp(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }

// directions of the model
extern const cS3DVector3 DAT_00b098f8;    // (0, 1, 0), up
extern const cS3DVector3 DAT_00b09904;    // (0, 0, 1), forward
extern const cS3DVector3 DAT_00b09910;    // (1, 0, 0), axis of the pitch
extern const cS3DVector3 DAT_00b0991c;    // (0, 1, 0), axis of the yaw

struct tFlightControls
{
	cS3DVector3 field_0x00;
	float throttle;           // +0x0c
	float flaps;              // +0x10
	float field_0x14;
};

class cSC4Airplane
{
public:
	cS3DVector3 ComputeForce(const cS3DVector3 &velocity, const cS3DVector3 &heading, const tFlightControls &controls);

private:
	char pad_0x000[0x1ec];
	int state;                   // +0x1ec
	char pad_0x1f0[0x240 - 0x1f0];
	float pitchAngle;            // +0x240
	float rollAngle;             // +0x244
	float yawAngle;              // +0x248
	float mass;                  // +0x24c
	float wingArea;              // +0x250
	float minSpeed;              // +0x254
	float maxSpeed;              // +0x258
	char pad_0x25c[0x280 - 0x25c];
	float maxThrust;             // +0x280
	float flapFactor;            // +0x284
	char pad_0x288[0x298 - 0x288];
	float stallAngle;            // +0x298
	float liftAtZero;            // +0x29c
	float liftAtStall;           // +0x2a0
	float liftAtRightAngle;      // +0x2a4
};

// Row 0 is written on its own.  Inferred from the order of its products in the binary (y, x, z at 004FF06C; rows 1 and 2
// have y, z, x).
inline cS3DVector3 RotateSide(const cS3DMatrix3 &a, const cS3DVector3 &v)
{
	cS3DVector3 result;
	result[0] = a.rows[0].z * v.z + (a.rows[0].x * v.x + a.rows[0].y * v.y);
	for (int i = 1; i < 3; ++i)
		result[i] = Dot(a.rows[i], v);
	return result;
}
// codegen-only: the results with a name of their own in SetRotation (y2, x2, z2), in CosineOf (square) and in the function (such as
// topDrag, flapLift, liftSpeed, slope, over, weight, missing, missingMass and resist).  cl orders the products of a sum by the numbers
// of its symbols, so the set of names decides the order in row 0 of RotateSide; the binary does not show the names.
#pragma code_seg(".text$004FE850")
cS3DVector3 cSC4Airplane::ComputeForce(const cS3DVector3 &velocity, const cS3DVector3 &heading, const tFlightControls &controls)
{
	// the drag factor at which full thrust just holds the greatest speed
	float topPressure = maxSpeed * maxSpeed * wingArea * 0.5f;
	float topDrag = topPressure * 0.1f;
	float dragFactor = maxThrust / topDrag;
	cS3DVector3 direction = velocity;
	float startSpeed = velocity.Length();
	if (startSpeed < 0.0001f)
		direction = heading;
	direction.Normalize();

	cS3DVector3 modelSide;
	// codegen-only: Cross(forward, up) of the model written out with .x.  Through the inline Cross cl loads DAT_00b098f8.x first
	// in two products (0x004FE94D, 0x004FE973); the binary loads the component of DAT_00b09904 first there.
	modelSide.Set(DAT_00b09904[1] * DAT_00b098f8[2] - DAT_00b09904[2] * DAT_00b098f8[1],
		DAT_00b09904[2] * DAT_00b098f8.x - DAT_00b09904.x * DAT_00b098f8[2],
		DAT_00b09904.x * DAT_00b098f8[1] - DAT_00b09904[1] * DAT_00b098f8.x);
	// One transform for all three rotations: the binary keeps its nine matrix elements at +0x64 of the frame, and
	// the unused words around them are the change flags, position and scale (0x38 bytes from +0x60).
	cS3DTransform turn;
	turn.SetAxisAngle(DAT_00b09910, -pitchAngle);
	// The binary loads the global component first in both products of this rotation (0x004FEADD to 0x004FEBBD). In every form
	// tested here cl does that only if the function names the matrix elements itself first, so this one is written out.
	cS3DVector3 forward(turn.rotation.rows[0].x * DAT_00b09904.x + (turn.rotation.rows[0].y * DAT_00b09904.y + turn.rotation.rows[0].z * DAT_00b09904.z),
		turn.rotation.rows[1].x * DAT_00b09904.x + (turn.rotation.rows[1].y * DAT_00b09904.y + turn.rotation.rows[1].z * DAT_00b09904.z),
		turn.rotation.rows[2].x * DAT_00b09904.x + (turn.rotation.rows[2].y * DAT_00b09904.y + turn.rotation.rows[2].z * DAT_00b09904.z));
	cS3DVector3 up = turn.rotation * DAT_00b098f8;
	float yaw = -yawAngle;
	turn.SetAxisAngle(DAT_00b0991c, yaw);
	forward = turn.rotation * forward;
	up = turn.rotation * up;
	turn.SetAxisAngle(forward, rollAngle);
	up = turn.rotation * up;
	// the binary keeps this length at +0x38 and divides by it a second time (0x004FEFA0)
	float length = forward.Length();
	float inverse = DAT_00b098f4 / length;
	cS3DVector3 front = forward * inverse;
	cS3DVector3 across = Cross(up, front);
	cS3DVector3 side = across.Normalized();
	up = Cross(front, side);
	cS3DMatrix3 orientation;
	orientation.SetColumn(0, side);
	orientation.SetColumn(1, up);
	orientation.SetColumn(2, front);

	cS3DVector3 wing = RotateSide(orientation, modelSide);
	wing.Normalize();

	float currentSpeed = velocity.Length();
	float headingCosine = CosineOf(heading.y);
	float directionCosine = CosineOf(direction[1]);
	float headingSine = heading.y;
	cS3DVector2 headingSlope(headingCosine, headingSine);
	cS3DVector2 directionSlope(directionCosine, direction[1]);
	float attackCosine = Clamp(Dot(headingSlope, directionSlope), -1.0f, 1.0f);
	float attack = (float)acos(attackCosine);
	const float rightAngle = 1.5707964f;
	attack = Clamp(attack, 0.0f, rightAngle);
	// a vector: the binary keeps its y component in the middle of the slot of three at +0x10 (0x004FF1C7)
	float weight = mass * -9.8f;
	cS3DVector3 gravity(0.0f, weight, 0.0f);
	float flaps = controls.flaps;
	float flapLift = flapFactor * flaps + 1.0f;
	float liftSpeed = flapLift * currentSpeed;
	float pressure = liftSpeed * currentSpeed * wingArea * 0.5f;
	float liftFactor;
	if (attack <= stallAngle)
	{
		float rise = liftAtStall - liftAtZero;
		float slope = rise / stallAngle;
		liftFactor = slope * attack + liftAtZero;
	}
	else
	{
		float over = attack - stallAngle;
		float fall = liftAtRightAngle - liftAtStall;
		liftFactor = fall * over / (1.5707964f - stallAngle) + liftAtStall;
	}
	cS3DVector3 lift = Cross(wing, direction);
	float liftSize = liftFactor * pressure;
	lift = lift * liftSize;
	float throttle = controls.throttle;
	float thrust = throttle * maxThrust;
	if (state <= 1 && controls.throttle < 0.0f && Dot(velocity, heading) < 0.0f)
		thrust = 0.0f;
	cS3DVector3 push = thrust * heading;
	float dragShape = attack * attack + 0.1f;
	float drag = dragShape * pressure * dragFactor;
	float extraDrag = 0.0f;
	if (state <= 1 && lift.y < -gravity.y)
	{
		float perWeight = -1.0f / gravity.y;
		float missing = 1.0f - lift.y * perWeight;
		float missingMass = missing * mass;
		extraDrag = missingMass * currentSpeed * 0.1f;
	}
	cS3DVector3 force;
	float total = drag + extraDrag;
	// codegen-only: 0.0f - total, compiled to fchs.  With -total the last pop ebx stands one place too early (0x004FF388).
	cS3DVector3 resist = (0.0f - total) * direction;
	force = AddNamed(lift + gravity, push) + resist;
	return force;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: 68656c6c; model claude-opus-5-6
