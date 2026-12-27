#include <math.h>

class cRZRandom_0080B730
{
public:
	double RandomDoubleRangeUniform(double low, double high);   // 0x913761
};
extern float gOne_00B0EC64_0080B730;   // 1.0f

// components are written through operator[] here, as the direct neighbour 0080B490 reads them
struct cS3DVector3_0080B730
{
	float x, y, z;

	cS3DVector3_0080B730() {}
	cS3DVector3_0080B730(const cS3DVector3_0080B730 &v) : x(v.x), y(v.y), z(v.z) {}
	float &operator[](int i) { return (&x)[i]; }
	float LengthSquared() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
	void Normalize() { float inverse = gOne_00B0EC64_0080B730 / Length(); x *= inverse; y *= inverse; z *= inverse; }
};

// random point on the unit sphere: points of the cube outside the sphere are rejected
#pragma code_seg(".text$0080B730")
cS3DVector3_0080B730 RandomUnitVector_0080B730(cRZRandom_0080B730 &random)
{
	cS3DVector3_0080B730 v;
	float lengthSquared;
	do
	{
		v[0] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		v[1] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		v[2] = (float)random.RandomDoubleRangeUniform(-1.0, 1.0);
		lengthSquared = v.LengthSquared();
	}
	while (lengthSquared > 1.0f || lengthSquared < 0.0001);
	v.Normalize();
	return v;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
