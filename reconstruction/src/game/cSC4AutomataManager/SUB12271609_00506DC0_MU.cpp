#include <math.h>
#include "gzcom.h"
#pragma intrinsic(sqrt)

extern const float DAT_00b09978_00506DC0;   // 1.0f

struct cS3DVector3_00506DC0
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }

	cS3DVector3_00506DC0(float x, float y, float z) : x(x), y(y), z(z) {}
	cS3DVector3_00506DC0 &operator=(const cS3DVector3_00506DC0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	cS3DVector3_00506DC0 &operator+=(const cS3DVector3_00506DC0 &other) { x += other.x; y += other.y; z += other.z; return *this; }
	cS3DVector3_00506DC0 operator+(const cS3DVector3_00506DC0 &other) const { return cS3DVector3_00506DC0(x + other.x, y + other.y, z + other.z); }
	void Set(float newX, float newY, float newZ) { x = newX; y = newY; z = newZ; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};

class cRZRandomMT_00506DC0
{
public:
	double Rand();   // 0x00913A29
};

class cISC4City_00506DC0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00506DC0() = 0; virtual void vfn_0x10_00506DC0() = 0; virtual void vfn_0x14_00506DC0() = 0; virtual void vfn_0x18_00506DC0() = 0;
	virtual void vfn_0x1c_00506DC0() = 0; virtual void vfn_0x20_00506DC0() = 0; virtual void vfn_0x24_00506DC0() = 0; virtual void vfn_0x28_00506DC0() = 0;
	virtual void vfn_0x2c_00506DC0() = 0; virtual void vfn_0x30_00506DC0() = 0; virtual void vfn_0x34_00506DC0() = 0; virtual void vfn_0x38_00506DC0() = 0;
	virtual void vfn_0x3c_00506DC0() = 0; virtual void vfn_0x40_00506DC0() = 0; virtual void vfn_0x44_00506DC0() = 0; virtual void vfn_0x48_00506DC0() = 0;
	virtual void vfn_0x4c_00506DC0() = 0; virtual void vfn_0x50_00506DC0() = 0; virtual void vfn_0x54_00506DC0() = 0; virtual void vfn_0x58_00506DC0() = 0;
	virtual void vfn_0x5c_00506DC0() = 0; virtual void vfn_0x60_00506DC0() = 0; virtual void vfn_0x64_00506DC0() = 0; virtual void vfn_0x68_00506DC0() = 0;
	virtual void vfn_0x6c_00506DC0() = 0; virtual void vfn_0x70_00506DC0() = 0; virtual void vfn_0x74_00506DC0() = 0; virtual void vfn_0x78_00506DC0() = 0;
	virtual void vfn_0x7c_00506DC0() = 0; virtual void vfn_0x80_00506DC0() = 0; virtual void vfn_0x84_00506DC0() = 0; virtual void vfn_0x88_00506DC0() = 0;
	virtual void vfn_0x8c_00506DC0() = 0; virtual void vfn_0x90_00506DC0() = 0; virtual void vfn_0x94_00506DC0() = 0; virtual void vfn_0x98_00506DC0() = 0;
	virtual void vfn_0x9c_00506DC0() = 0; virtual void vfn_0xa0_00506DC0() = 0; virtual void vfn_0xa4_00506DC0() = 0; virtual void vfn_0xa8_00506DC0() = 0;
	virtual void vfn_0xac_00506DC0() = 0; virtual void vfn_0xb0_00506DC0() = 0; virtual void vfn_0xb4_00506DC0() = 0; virtual void vfn_0xb8_00506DC0() = 0;
	virtual void vfn_0xbc_00506DC0() = 0; virtual void vfn_0xc0_00506DC0() = 0; virtual void vfn_0xc4_00506DC0() = 0; virtual void vfn_0xc8_00506DC0() = 0;
	virtual void vfn_0xcc_00506DC0() = 0; virtual void vfn_0xd0_00506DC0() = 0; virtual void vfn_0xd4_00506DC0() = 0; virtual void vfn_0xd8_00506DC0() = 0;
	virtual void vfn_0xdc_00506DC0() = 0; virtual void vfn_0xe0_00506DC0() = 0; virtual void vfn_0xe4_00506DC0() = 0; virtual void vfn_0xe8_00506DC0() = 0;
	virtual void vfn_0xec_00506DC0() = 0; virtual void vfn_0xf0_00506DC0() = 0; virtual void vfn_0xf4_00506DC0() = 0; virtual void vfn_0xf8_00506DC0() = 0;
	virtual void vfn_0xfc_00506DC0() = 0; virtual void vfn_0x100_00506DC0() = 0; virtual void vfn_0x104_00506DC0() = 0; virtual void vfn_0x108_00506DC0() = 0;
	virtual void vfn_0x10c_00506DC0() = 0; virtual void vfn_0x110_00506DC0() = 0; virtual void vfn_0x114_00506DC0() = 0; virtual void vfn_0x118_00506DC0() = 0;
	virtual void vfn_0x11c_00506DC0() = 0; virtual void vfn_0x120_00506DC0() = 0; virtual void vfn_0x124_00506DC0() = 0; virtual void vfn_0x128_00506DC0() = 0;
	virtual void vfn_0x12c_00506DC0() = 0; virtual void vfn_0x130_00506DC0() = 0; virtual void vfn_0x134_00506DC0() = 0; virtual void vfn_0x138_00506DC0() = 0;
	virtual void vfn_0x13c_00506DC0() = 0; virtual void vfn_0x140_00506DC0() = 0; virtual void vfn_0x144_00506DC0() = 0; virtual void vfn_0x148_00506DC0() = 0;
	virtual void vfn_0x14c_00506DC0() = 0; virtual void vfn_0x150_00506DC0() = 0; virtual void vfn_0x154_00506DC0() = 0; virtual void vfn_0x158_00506DC0() = 0;
	virtual void vfn_0x15c_00506DC0() = 0; virtual void vfn_0x160_00506DC0() = 0; virtual void vfn_0x164_00506DC0() = 0; virtual void vfn_0x168_00506DC0() = 0;
	virtual float CellWidthX() const = 0;   // +0x16c
	virtual void vfn_0x170_00506DC0() = 0;
	virtual int CellCountX() const = 0;     // +0x174
};
extern cISC4City_00506DC0 *gCity_00506DC0;   // 0x00B43CEC

class cISTETerrain_00506DC0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00506DC0() = 0; virtual void vfn_0x10_00506DC0() = 0; virtual void vfn_0x14_00506DC0() = 0; virtual void vfn_0x18_00506DC0() = 0;
	virtual void vfn_0x1c_00506DC0() = 0; virtual void vfn_0x20_00506DC0() = 0; virtual void vfn_0x24_00506DC0() = 0; virtual void vfn_0x28_00506DC0() = 0;
	virtual void vfn_0x2c_00506DC0() = 0; virtual void vfn_0x30_00506DC0() = 0;
	virtual float GetAltitude(float x, float z) const = 0;   // +0x34
};
extern cISTETerrain_00506DC0 *gTerrain_00506DC0;   // 0x00B43CF4

class cSC4AutomataManager_00506DC0
{
public:
	virtual void vfn_0x00_00506DC0(); virtual void vfn_0x04_00506DC0(); virtual void vfn_0x08_00506DC0(); virtual void vfn_0x0c_00506DC0();
	virtual void vfn_0x10_00506DC0(); virtual void vfn_0x14_00506DC0(); virtual void vfn_0x18_00506DC0(); virtual void vfn_0x1c_00506DC0();
	virtual void vfn_0x20_00506DC0(); virtual void vfn_0x24_00506DC0(); virtual void vfn_0x28_00506DC0(); virtual void vfn_0x2c_00506DC0();
	virtual void vfn_0x30_00506DC0(); virtual void vfn_0x34_00506DC0(); virtual void vfn_0x38_00506DC0(); virtual void vfn_0x3c_00506DC0();
	virtual bool GetRandomCreationPoint(uint32_t group, const cS3DVector3_00506DC0 &center, float minRadius, float maxRadius, cS3DVector3_00506DC0 &point, uint32_t flags, cS3DVector3_00506DC0 *normal); virtual void vfn_0x44_00506DC0(); virtual void vfn_0x48_00506DC0(); virtual void vfn_0x4c_00506DC0();
	virtual void vfn_0x50_00506DC0(); virtual void vfn_0x54_00506DC0(); virtual void vfn_0x58_00506DC0(); virtual void vfn_0x5c_00506DC0();
	virtual void vfn_0x60_00506DC0(); virtual void vfn_0x64_00506DC0(); virtual void vfn_0x68_00506DC0(); virtual void vfn_0x6c_00506DC0();
	virtual void vfn_0x70_00506DC0(); virtual void vfn_0x74_00506DC0();
	virtual bool CanCreateGroup_00506DC0(uint32_t group) const;   // +0x78

	char pad_0x04[0x50 - 0x04];
	cRZRandomMT_00506DC0 random;   // +0x50
};

// Picks a random point around the centre; with flag 0x40000 the height is random too, without it the point lies on the ground.
#pragma code_seg(".text$00506DC0")
bool cSC4AutomataManager_00506DC0::GetRandomCreationPoint(uint32_t group, const cS3DVector3_00506DC0 &center, float minRadius, float maxRadius, cS3DVector3_00506DC0 &point, uint32_t flags, cS3DVector3_00506DC0 *normal)
{
	if (CanCreateGroup_00506DC0(group))
	{
		// The city pointer is loaded for the first call and copied to edi for the second (0x00506DDA to 0x00506DF6):
		// one call through the global, one through a local set from it, as in the matched 0x00423140 and 0x00567DF0.
		cISC4City_00506DC0 *city = gCity_00506DC0;
		float cityWidth = city->CellWidthX() * gCity_00506DC0->CellCountX();
		if (maxRadius < minRadius)
			maxRadius = minRadius;
		else if (maxRadius > cityWidth)
			maxRadius = cityWidth;

		float radius = random.Rand() * maxRadius - minRadius + minRadius;
		point[0] = random.Rand() * 2.0 - 1.0;
		if (flags & 0x40000)
			point[1] = random.Rand();
		else
			point[1] = 0.0f;
		point[2] = random.Rand() * 2.0 - 1.0;

		// Three separate floats: y and z have slots of their own (the dead minRadius and group arguments) and are read there
		// again for the offset (0x00506EE8, 0x00506EF4); a vector local or Normalize member does not give this.
		float inverse = DAT_00b09978_00506DC0 / point.Length();
		float unitX = point.x * inverse;
		float unitY = point.y * inverse;
		float unitZ = point.z * inverse;
		point.Set(unitX, unitY, unitZ);
		cS3DVector3_00506DC0 offset(unitX * radius, unitY * radius, unitZ * radius);
		point = offset + center;
		if (!(flags & 0x40000))
			point.y = gTerrain_00506DC0->GetAltitude(point[0], point[2]);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
