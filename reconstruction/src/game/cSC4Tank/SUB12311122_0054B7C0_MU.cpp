// cSC4Tank: turns the turret and the gun models by the turret angle and the gun elevation (member names inferred).
#include <math.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#pragma intrinsic(sin, cos, sqrt)
// __forceinline: the binary expands all of these. Found by trial, and only the mixture fits: the brackets round the sums, the parameters by
// const float &, the subscripts in Cross and in the copy constructor, AimModels as a function of its own, the order in cS3DTransform::SetIdentity,
// the vectors that are declared first and assigned after, the result variable in Tick.
extern const float DAT_00b0a078_0054B7C0;     // numerator of the vector normalisation (1.0f)
#define SLOTS8(n) virtual void s##n##0(); virtual void s##n##1(); virtual void s##n##2(); virtual void s##n##3(); \
	virtual void s##n##4(); virtual void s##n##5(); virtual void s##n##6(); virtual void s##n##7();
#define SLOTS64(n) SLOTS8(n##0) SLOTS8(n##1) SLOTS8(n##2) SLOTS8(n##3) SLOTS8(n##4) SLOTS8(n##5) SLOTS8(n##6) SLOTS8(n##7)
struct cS3DVector3_0054B7C0
{
	float x, y, z;
	cS3DVector3_0054B7C0() {}
	cS3DVector3_0054B7C0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_0054B7C0(const cS3DVector3_0054B7C0 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_0054B7C0 &operator=(const cS3DVector3_0054B7C0 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_0054B7C0 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	float operator[](int i) const { return (&x)[i]; }
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float LengthSquared() const { return (x * x + y * y + z * z); }
	float Length() const { return sqrtf(LengthSquared()); }
	cS3DVector3_0054B7C0 operator*(float f) const { return cS3DVector3_0054B7C0(x * f, y * f, z * f); }
};

inline float Dot_0054B7C0(const cS3DVector3_0054B7C0 &a, const cS3DVector3_0054B7C0 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline cS3DVector3_0054B7C0 Cross_0054B7C0(const cS3DVector3_0054B7C0 &a, const cS3DVector3_0054B7C0 &b) { return cS3DVector3_0054B7C0(a.y * b[2] - a.z * b[1], a.z * b[0] - a.x * b[2], a.x * b[1] - a.y * b[0]); }
__forceinline cS3DVector3_0054B7C0 Normalized_0054B7C0(const cS3DVector3_0054B7C0 &v) { return v * (DAT_00b0a078_0054B7C0 / v.Length()); }
struct cS3DMatrix3_0054B7C0
{
	cS3DVector3_0054B7C0 rows[3];
	__forceinline cS3DMatrix3_0054B7C0() {}
	__forceinline cS3DMatrix3_0054B7C0(const cS3DMatrix3_0054B7C0 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3_0054B7C0 &operator=(const cS3DMatrix3_0054B7C0 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	__forceinline cS3DMatrix3_0054B7C0(const cS3DVector3_0054B7C0 &row0, const cS3DVector3_0054B7C0 &row1, const cS3DVector3_0054B7C0 &row2) { rows[0] = row0; rows[1] = row1; rows[2] = row2; }
	void SetColumn(int i, const cS3DVector3_0054B7C0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	__forceinline void SetRotation(const cS3DVector3_0054B7C0 &q, float w)
	{
		float yy = 2.0f * (q.y * q.y);
		float xx = 2.0f * (q.x * q.x);
		float zz = 2.0f * (q.z * q.z);
		rows[2][2] = 1.0f - xx - yy;
		rows[1][1] = 1.0f - xx - zz;
		rows[0][0] = 1.0f - yy - zz;
		float xz = 2.0f * (q.z * q.x);
		float xy = 2.0f * (q.y * q.x);
		float xw = 2.0f * (q.x * w);
		float yz = 2.0f * (q.z * q.y);
		float yw = 2.0f * (q.y * w);
		float zw = 2.0f * (q.z * w);
		rows[0][1] = xy + zw;
		rows[0][2] = xz - yw;
		rows[1][0] = xy - zw;
		rows[1][2] = yz + xw;
		rows[2][0] = yw + xz;
		rows[2][1] = yz - xw;
	}
	__forceinline void SetAxisAngle(const cS3DVector3_0054B7C0 &axis, float angle)
	{
		float half = angle * -0.5f;
		cS3DVector3_0054B7C0 q(Normalized_0054B7C0(axis));
		q *= (float)sin(half);
		SetRotation(q, (float)cos(half));
	}
};
__forceinline cS3DVector3_0054B7C0 operator*(const cS3DMatrix3_0054B7C0 &a, const cS3DVector3_0054B7C0 &v)
{
	return cS3DVector3_0054B7C0(Dot_0054B7C0(a.rows[0], v), Dot_0054B7C0(a.rows[1], v), Dot_0054B7C0(a.rows[2], v));
}
__forceinline cS3DMatrix3_0054B7C0 operator*(const cS3DMatrix3_0054B7C0 &a, const cS3DMatrix3_0054B7C0 &b)
{
	cS3DMatrix3_0054B7C0 result(
		cS3DVector3_0054B7C0((a.rows[0][0] * b.rows[0][0] + a.rows[0][1] * b.rows[1][0] + a.rows[0][2] * b.rows[2][0]),
			(a.rows[0][0] * b.rows[0][1] + a.rows[0][1] * b.rows[1][1] + a.rows[0][2] * b.rows[2][1]),
			(a.rows[0][0] * b.rows[0][2] + a.rows[0][1] * b.rows[1][2] + a.rows[0][2] * b.rows[2][2])),
		cS3DVector3_0054B7C0((a.rows[1][0] * b.rows[0][0] + a.rows[1][1] * b.rows[1][0] + a.rows[1][2] * b.rows[2][0]),
			(a.rows[1][0] * b.rows[0][1] + a.rows[1][1] * b.rows[1][1] + a.rows[1][2] * b.rows[2][1]),
			(a.rows[1][0] * b.rows[0][2] + a.rows[1][1] * b.rows[1][2] + a.rows[1][2] * b.rows[2][2])),
		cS3DVector3_0054B7C0((a.rows[2][0] * b.rows[0][0] + a.rows[2][1] * b.rows[1][0] + a.rows[2][2] * b.rows[2][0]),
			(a.rows[2][0] * b.rows[0][1] + a.rows[2][1] * b.rows[1][1] + a.rows[2][2] * b.rows[2][1]),
			(a.rows[2][0] * b.rows[0][2] + a.rows[2][1] * b.rows[1][2] + a.rows[2][2] * b.rows[2][2])));
	return result;
}
struct cS3DTransform_0054B7C0
{
	unsigned char changeCount, changeFlags;
	cS3DMatrix3_0054B7C0 rotation;
	cS3DVector3_0054B7C0 position;
	float scale;
	__forceinline cS3DTransform_0054B7C0() : changeCount(0), changeFlags(0) { SetIdentity(); }
	// every component of the position next to its column of the rotation, known only from the bytes
	__forceinline void SetIdentity()
	{
		position.x = 0.0f;
		cS3DVector3_0054B7C0 xAxis(1.0f, 0.0f, 0.0f);
		rotation.SetColumn(0, xAxis);
		position.y = 0.0f;
		cS3DVector3_0054B7C0 yAxis(0.0f, 1.0f, 0.0f);
		rotation.SetColumn(1, yAxis);
		position.z = 0.0f;
		cS3DVector3_0054B7C0 zAxis(0.0f, 0.0f, 1.0f);
		rotation.SetColumn(2, zAxis);
		SetScale(1.0f);
	}
	void SetScale(const float &newScale) { scale = newScale; }
	__forceinline void Rotate(const cS3DVector3_0054B7C0 &axis, const float &angle)
	{
		cS3DMatrix3_0054B7C0 turn;
		turn.SetAxisAngle(axis, angle);
		rotation = rotation * turn;
		changeFlags |= 4;
		++changeCount;
	}
	__forceinline void TransformVector(cS3DVector3_0054B7C0 &v) const
	{
		v = rotation * v;
		v *= scale;
	}
};
class cISC4DirectedModel_0054B7C0                               // the turret and the gun; only slot 2 is known here
{
public:
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetDirection(const cS3DVector3_0054B7C0 &direction, const cS3DVector3_0054B7C0 &up);   // +0x08
};
class cTankGunEffect_0054B7C0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void Update();                               // +0x14
};
class cSC4Tank_0054B7C0
{
public:
	SLOTS64(1) SLOTS64(2) SLOTS64(3) virtual void vfn_0x300(); virtual void vfn_0x304();
	virtual void vfn_0x308();
	virtual void vfn_0x30c(); virtual void vfn_0x310();
	virtual void vfn_0x314();
	bool DoAnimationTick(uint32_t tick, float elapsed);               // 0x0055BA20
	bool Tick(uint32_t tick, float elapsed);
	__forceinline void AimModels(const float &angle);
	char pad_0x004[0x58 - 0x04];
	cS3DVector3_0054B7C0 direction;                               // +0x58
	char pad_0x064[0x340 - 0x64];
	bool isDriven;                                       // +0x340
	char pad_0x341[0x34c - 0x341];
	float turretAngle;                                   // +0x34c
	float gunElevation;                                  // +0x350
	char pad_0x354[0x35c - 0x354];
	cRZAutoRefCount<cISC4DirectedModel_0054B7C0> turret;                          // +0x35c
	cRZAutoRefCount<cISC4DirectedModel_0054B7C0> gun;                             // +0x360
	char pad_0x364[4];
	cTankGunEffect_0054B7C0 gunEffect;                            // +0x368
};
// turns the turret by the angle and half the elevation of the gun, and the gun by the angle and the full elevation
__forceinline void cSC4Tank_0054B7C0::AimModels(const float &angle)
{
	cS3DVector3_0054B7C0 side;
	side.Set(-direction.z, 0.0f, direction.x);
	cS3DVector3_0054B7C0 up;
	up = Cross_0054B7C0(side, direction);
	cS3DTransform_0054B7C0 turretRotation;
	cS3DVector3_0054B7C0 turretDirection(direction);
	turretRotation.Rotate(up, angle);
	turretRotation.Rotate(side, gunElevation * 0.5f);
	turretRotation.TransformVector(turretDirection);
	turret->SetDirection(turretDirection, up);
	cS3DVector3_0054B7C0 gunDirection;
	gunDirection = direction;
	cS3DTransform_0054B7C0 gunRotation;
	gunRotation.Rotate(up, angle);
	gunRotation.Rotate(side, gunElevation);
	gunRotation.TransformVector(gunDirection);
	gun->SetDirection(gunDirection, up);
}
#pragma code_seg(".text$0054B7C0")
bool cSC4Tank_0054B7C0::Tick(uint32_t tick, float elapsed)
{
	DoAnimationTick(tick, elapsed);
	if (isDriven && turret && gun)
		AimModels(turretAngle);
	gunEffect.Update();
	vfn_0x308();
	vfn_0x314();
	bool result = true;
	return result;
}
#pragma code_seg()
