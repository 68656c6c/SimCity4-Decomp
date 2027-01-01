// cSC4Watercraft_0056AF90: one step of the crash onto land (state 0x46). In the first half of the time the boat may slide on over the
// terrain; every step also rolls it about its last direction and turns its heading, until the largest roll (member names inferred,
// two as in the integrated 0x00568570; the method keeps the name of the function list).
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, acos, fabs)
extern const float DAT_00b0a18c_0056AF90;     // numerator of the vector normalisation (1.0f)
extern float DAT_00b22a80_0056AF90;           // default fill value of an unset vector component
// codegen-only: every __forceinline in this file; as plain inline functions they stay calls that the original does not have.
// codegen-only: the subscripts in operator=, Normalize, Normalized_0056AF90 and operator*, the right operand of operator+ by value, the copy in
// RotateVector, q set by an assignment after its declaration, and the local name level; the binary shows none of these.
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() : x(DAT_00b22a80_0056AF90), y(DAT_00b22a80_0056AF90), z(DAT_00b22a80_0056AF90) {}
	cS3DVector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3(const cS3DVector3 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &other) { x = other[0]; y = other[1]; z = other[2]; return *this; }
	cS3DVector3 &operator*=(float factor) { for (int i = 0; i < 3; ++i) (&x)[i] *= factor; return *this; }
	cS3DVector3 &operator/=(float divisor) { float factor = DAT_00b0a18c_0056AF90 / divisor; x *= factor; y *= factor; z *= factor; return *this; }
	cS3DVector3 operator-() const { return cS3DVector3(-x, -y, -z); }
	static float Length(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	void Normalize()
	{
		float factor = DAT_00b0a18c_0056AF90 / Length(x, y, z);
		(*this)[0] = factor * (*this)[0];
		(*this)[1] = factor * (*this)[1];
		(*this)[2] = factor * (*this)[2];
	}
};
inline float Dot(const cS3DVector3 &a, const cS3DVector3 &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline cS3DVector3 operator*(const cS3DVector3 &v, float factor)
{
	cS3DVector3 result;
	result[0] = v[0] * factor;
	result[1] = v[1] * factor;
	result[2] = v[2] * factor;
	return result;
}
inline cS3DVector3 operator+(const cS3DVector3 &a, cS3DVector3 b) { return cS3DVector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3 Cross(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
// The order of the operands in the last cross product (0056BC70 to 0056BC97) needs right to be made from the finished result, not assigned first.
inline cS3DVector3 Normalized_0056AF90(const cS3DVector3 &v)
{
	float factor = DAT_00b0a18c_0056AF90 / v.Length();
	return cS3DVector3(v[0] * factor, v[1] * factor, v[2] * factor);
}
struct cS3DMatrix3
{
	cS3DVector3 rows[3];
	__forceinline cS3DMatrix3() {}
	void SetColumn(int i, const cS3DVector3 &v) { rows[0][i] = v[0]; rows[1][i] = v[1]; rows[2][i] = v[2]; }
	__forceinline void SetRotation(const cS3DVector3 &q, float w)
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
	__forceinline void SetAxisAngle(const cS3DVector3 &axis, float angle)
	{
		angle *= -0.5f;
		cS3DVector3 q;
		q = axis;
		q /= axis.Length();
		q *= (float)sin(angle);
		SetRotation(q, (float)cos(angle));
	}
};
inline cS3DVector3 operator*(const cS3DMatrix3 &a, const cS3DVector3 &v)
{
	cS3DVector3 result;
	result[0] = Dot(a.rows[0], v);
	result[1] = Dot(a.rows[1], v);
	result[2] = Dot(a.rows[2], v);
	return result;
}
struct cS3DTransform
{
	unsigned char changeCount;
	unsigned char changeFlags;       // 1 moved, 4 rotated
	cS3DMatrix3 rotation;            // +0x04
	cS3DVector3 position;            // +0x28
	float scale;                     // +0x34
	__forceinline void TransformVector(cS3DVector3 &v) const { v = rotation * v; v *= scale; }
	__forceinline void RotateVector(cS3DVector3 &v) const { cS3DVector3 old(v); v = rotation * old; }
	__forceinline cS3DTransform() { Reset(); }
	// also called by itself before GetTransform, as in the matched 00495430
	__forceinline void Reset()
	{
		rotation.SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		rotation.SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		rotation.SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
		scale = 1.0f;
		position = cS3DVector3(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	__forceinline void SetRotation(const cS3DVector3 &axis, float angle) { rotation.SetAxisAngle(axis, angle); changeFlags |= 4; ++changeCount; }
	__forceinline void SetPosition(const cS3DVector3 &newPosition) { position = newPosition; changeFlags |= 1; ++changeCount; }
	// as in the matched 00569E70
	__forceinline void SetDirection(const cS3DVector3 &direction, const cS3DVector3 &up)
	{
		cS3DVector3 forward(direction);
		forward.Normalize();
		cS3DVector3 right(Normalized_0056AF90(Cross(up, forward)));
		cS3DVector3 newUp_0056AF90(Cross(forward, right));
		rotation.SetColumn(0, right);
		rotation.SetColumn(1, newUp_0056AF90);
		rotation.SetColumn(2, forward);
		changeFlags |= 4;
		++changeCount;
	}
};
class cISTETerrain
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual float GetMaxSurfaceLevel(int x, int z);                                    // +0x48
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68_0056AF90();
	virtual void GetLerpedNormal(float x, float z, cS3DVector3 *normal);                  // +0x6c
};
class cISC4City
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68_0056AF90(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74_0056AF90();
	virtual void vfn_0x78_0056AF90(); virtual void vfn_0x7c_0056AF90(); virtual void vfn_0x80_0056AF90(); virtual void vfn_0x84_0056AF90(); virtual void vfn_0x88_0056AF90();
	virtual void vfn_0x8c_0056AF90(); virtual void vfn_0x90_0056AF90(); virtual void vfn_0x94_0056AF90(); virtual void vfn_0x98_0056AF90(); virtual void vfn_0x9c_0056AF90();
	virtual void vfn_0xa0_0056AF90(); virtual void vfn_0xa4_0056AF90(); virtual void vfn_0xa8_0056AF90(); virtual void vfn_0xac_0056AF90(); virtual void vfn_0xb0_0056AF90();
	virtual void vfn_0xb4_0056AF90(); virtual void vfn_0xb8_0056AF90(); virtual void vfn_0xbc_0056AF90(); virtual void vfn_0xc0_0056AF90(); virtual void vfn_0xc4_0056AF90();
	virtual void vfn_0xc8_0056AF90(); virtual void vfn_0xcc_0056AF90(); virtual void vfn_0xd0_0056AF90(); virtual void vfn_0xd4_0056AF90(); virtual void vfn_0xd8_0056AF90();
	virtual void vfn_0xdc_0056AF90(); virtual void vfn_0xe0_0056AF90(); virtual void vfn_0xe4_0056AF90(); virtual void vfn_0xe8_0056AF90(); virtual void vfn_0xec_0056AF90();
	virtual void vfn_0xf0_0056AF90(); virtual void vfn_0xf4_0056AF90(); virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100_0056AF90();
	virtual void vfn_0x104_0056AF90(); virtual void vfn_0x108_0056AF90(); virtual void vfn_0x10c_0056AF90(); virtual void vfn_0x110_0056AF90(); virtual void vfn_0x114_0056AF90();
	virtual void vfn_0x118_0056AF90(); virtual void vfn_0x11c_0056AF90(); virtual void vfn_0x120_0056AF90(); virtual void vfn_0x124_0056AF90(); virtual void vfn_0x128_0056AF90();
	virtual void vfn_0x12c_0056AF90(); virtual void vfn_0x130_0056AF90(); virtual void vfn_0x134_0056AF90(); virtual void vfn_0x138_0056AF90(); virtual void vfn_0x13c_0056AF90();
	virtual void vfn_0x140_0056AF90(); virtual void vfn_0x144_0056AF90(); virtual void vfn_0x148_0056AF90(); virtual void vfn_0x14c_0056AF90(); virtual void vfn_0x150_0056AF90();
	virtual void vfn_0x154_0056AF90(); virtual void vfn_0x158_0056AF90(); virtual void vfn_0x15c_0056AF90(); virtual void vfn_0x160_0056AF90(); virtual void vfn_0x164_0056AF90();
	virtual void vfn_0x168_0056AF90(); virtual void vfn_0x16c_0056AF90(); virtual void vfn_0x170_0056AF90(); virtual void vfn_0x174_0056AF90(); virtual void vfn_0x178_0056AF90();
	virtual bool PositionToCell(float x, float z, int *cellX, int *cellZ);          // +0x17c
	virtual void vfn_0x180_0056AF90(); virtual void vfn_0x184_0056AF90();
	virtual bool LocationIsInBounds(float x, float z);                              // +0x188
};
extern cISTETerrain *DAT_00b43cf4_0056AF90;
extern cISC4City *DAT_00b43cec_0056AF90;
class cSC4Watercraft_0056AF90
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void GetTransform(cS3DTransform *transform);                            // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68_0056AF90(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74_0056AF90(); virtual void vfn_0x78_0056AF90(); virtual void vfn_0x7c_0056AF90(); virtual void vfn_0x80_0056AF90();
	virtual void vfn_0x84_0056AF90(); virtual void vfn_0x88_0056AF90(); virtual void vfn_0x8c_0056AF90(); virtual void vfn_0x90_0056AF90(); virtual void vfn_0x94_0056AF90();
	virtual void vfn_0x98_0056AF90(); virtual void vfn_0x9c_0056AF90(); virtual void vfn_0xa0_0056AF90(); virtual void vfn_0xa4_0056AF90(); virtual void vfn_0xa8_0056AF90();
	virtual void vfn_0xac_0056AF90(); virtual void vfn_0xb0_0056AF90(); virtual void vfn_0xb4_0056AF90(); virtual void vfn_0xb8_0056AF90(); virtual void vfn_0xbc_0056AF90();
	virtual void vfn_0xc0_0056AF90(); virtual void vfn_0xc4_0056AF90(); virtual void vfn_0xc8_0056AF90(); virtual void vfn_0xcc_0056AF90(); virtual void vfn_0xd0_0056AF90();
	virtual void vfn_0xd4_0056AF90(); virtual void vfn_0xd8_0056AF90(); virtual void vfn_0xdc_0056AF90(); virtual void vfn_0xe0_0056AF90(); virtual void vfn_0xe4_0056AF90();
	virtual void vfn_0xe8_0056AF90(); virtual void vfn_0xec_0056AF90(); virtual void vfn_0xf0_0056AF90(); virtual void vfn_0xf4_0056AF90(); virtual void vfn_0xf8();
	virtual void vfn_0xfc(); virtual void vfn_0x100_0056AF90(); virtual void vfn_0x104_0056AF90(); virtual void vfn_0x108_0056AF90(); virtual void vfn_0x10c_0056AF90();
	virtual void vfn_0x110_0056AF90(); virtual void vfn_0x114_0056AF90(); virtual void vfn_0x118_0056AF90(); virtual void vfn_0x11c_0056AF90(); virtual void vfn_0x120_0056AF90();
	virtual void vfn_0x124_0056AF90(); virtual void vfn_0x128_0056AF90();
	virtual void SetTransform(const cS3DTransform *transform);                      // +0x12c
	virtual void vfn_0x130_0056AF90(); virtual void vfn_0x134_0056AF90(); virtual void vfn_0x138_0056AF90(); virtual void vfn_0x13c_0056AF90(); virtual void vfn_0x140_0056AF90();
	virtual void vfn_0x144_0056AF90(); virtual void vfn_0x148_0056AF90(); virtual void vfn_0x14c_0056AF90(); virtual void vfn_0x150_0056AF90(); virtual void vfn_0x154_0056AF90();
	virtual void vfn_0x158_0056AF90(); virtual void vfn_0x15c_0056AF90(); virtual void vfn_0x160_0056AF90(); virtual void vfn_0x164_0056AF90(); virtual void vfn_0x168_0056AF90();
	virtual void vfn_0x16c_0056AF90(); virtual void vfn_0x170_0056AF90(); virtual void vfn_0x174_0056AF90(); virtual void vfn_0x178_0056AF90(); virtual void vfn_0x17c_0056AF90();
	virtual void vfn_0x180_0056AF90(); virtual void vfn_0x184_0056AF90(); virtual void vfn_0x188_0056AF90(); virtual void vfn_0x18c_0056AF90();
	virtual void vfn_0x190_0056AF90(int, int);                                               // +0x190
	virtual void vfn_0x194_0056AF90(); virtual void vfn_0x198_0056AF90(); virtual void vfn_0x19c_0056AF90(); virtual void vfn_0x1a0_0056AF90(); virtual void vfn_0x1a4_0056AF90();
	virtual void vfn_0x1a8_0056AF90(); virtual void vfn_0x1ac_0056AF90();
	void ApplyLean_0056AF90(cS3DTransform *transform);                                       // 0x005682F0
	bool RunOut(float dt);

	char pad_0x004[0x58 - 0x04];
	cS3DVector3 direction;                            // +0x58
	char pad_0x064[0x2c0 - 0x64];
	float timeInState;                                // +0x2c0
	float turned;                                     // +0x2c4
	char pad_0x2c8[2];
	bool sliding;                                     // +0x2ca
	char pad_0x2cb[0x2dc - 0x2cb];
	float speed, turnRate;                            // +0x2dc
	int field_0x2e4;
	cS3DVector3 lastPosition, currentPosition;        // +0x2e8
	cS3DVector3 lastDirection, currentDirection;      // +0x300
	char pad_0x318[0x354 - 0x318];
	float slideRate;                                  // +0x354
	char pad_0x358[0x398 - 0x358];
	float crashAnimDuration;                                 // +0x398
	int field_0x39c;
	float slideFriction;                              // +0x3a0
	float maxTurn;                                    // +0x3a4
	float maxCrashAngle;                                   // +0x3a8
	float maxStep;                                    // +0x3ac
};
#pragma code_seg(".text$0056AF90")
bool cSC4Watercraft_0056AF90::RunOut(float dt)
{
	if (timeInState >= crashAnimDuration)
		return false;
	if (sliding && crashAnimDuration * 0.5f > timeInState)
	{
		cS3DVector3 back(-currentDirection);
		cS3DVector3 normal;
		DAT_00b43cf4_0056AF90->GetLerpedNormal(currentPosition.x, currentPosition.z, &normal);
		back /= back.Length();
		normal /= normal.Length();
		if (acos(Dot(back, normal)) > maxCrashAngle)
		{
			speed *= slideFriction;
			cS3DTransform transform;
			ApplyLean_0056AF90(&transform);
			cS3DVector3 up;
			DAT_00b43cf4_0056AF90->GetLerpedNormal(currentPosition.x, currentPosition.z, &up);
			transform.RotateVector(up);
			cS3DVector3 position;
			float distance = dt * slideRate * speed;
			position = currentPosition + currentDirection * distance;
			if (DAT_00b43cec_0056AF90->LocationIsInBounds(position[0], position[2]))
			{
				int cellX = -1, cellZ = -1;
				DAT_00b43cec_0056AF90->PositionToCell(position[0], position[2], &cellX, &cellZ);
				float level = DAT_00b43cf4_0056AF90->GetMaxSurfaceLevel(cellX, cellZ);
				position[1] = level;
				if (fabs(position[1] - currentPosition.y) < maxStep)
				{
					transform.Reset();
					GetTransform(&transform);
					transform.SetPosition(position);
					transform.SetDirection(currentDirection, up);
					SetTransform(&transform);
					lastPosition = currentPosition;
					currentPosition = position;
					direction = currentDirection;
					vfn_0x190_0056AF90(1, 1);
					vfn_0x1a0_0056AF90();
					vfn_0x1ac_0056AF90();
				}
				else
					sliding = false;
			}
			else
				sliding = false;
		}
		else
			sliding = false;
	}
	if (timeInState < crashAnimDuration)
	{
		float progress = timeInState / crashAnimDuration;
		float turn;
		if (sliding && crashAnimDuration * 0.5f > timeInState)
			turn = progress * maxTurn - turned;
		else
			turn = progress * (maxTurn * 2.5f) - turned;
		turned += turn;
		if (turned < maxTurn)
		{
			cS3DTransform transform;
			GetTransform(&transform);
			cS3DVector3 heading(currentDirection);
			cS3DVector3 up;
			DAT_00b43cf4_0056AF90->GetLerpedNormal(currentPosition.x, currentPosition.z, &up);
			{
				cS3DTransform rotation;
				rotation.SetRotation(lastDirection, turned);
				rotation.TransformVector(up);
			}
			up *= DAT_00b0a18c_0056AF90 / up.Length();
			{
				cS3DTransform rotation;
				cS3DVector3 worldUp_0056AF90(0.0f, 1.0f, 0.0f);
				rotation.SetRotation(worldUp_0056AF90, turn);
				rotation.TransformVector(heading);
			}
			heading /= heading.Length();
			transform.SetPosition(currentPosition);
			transform.SetDirection(heading, up);
			SetTransform(&transform);
			currentDirection = heading;
			direction = currentDirection;
			vfn_0x190_0056AF90(1, 1);
			vfn_0x1a0_0056AF90();
			vfn_0x1ac_0056AF90();
			return true;
		}
	}
	return false;
}
#pragma code_seg()
