extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(float a, float b, float c) : x(a), y(b), z(c) {}
	float Dot(const cS3DVector3 &o) const { return x * o.x + y * o.y + z * o.z; }
	float LenSq() const { return x * x + y * y + z * z; }
};
inline float Length(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

#pragma code_seg(".text$005D71F0")
// Distance of a point from the line through origin with the given direction.
float PointDistanceToRay(const cS3DVector3 &point, const cS3DVector3 &origin, const cS3DVector3 &direction)
{
	// y and z of this product stand in a sum of their own: found by trial, with the product written whole six instructions differ.
	// Brackets, x + (y + z), fit as well.
	float yz = point.y * direction.y + point.z * direction.z;
	float t = ((point.x * direction.x + yz) - (origin.x * direction.x + origin.y * direction.y + origin.z * direction.z)) / direction.LenSq();
	cS3DVector3 q(t * direction.x + origin.x, t * direction.y + origin.y, t * direction.z + origin.z);
	return Length(point.x - q.x, point.y - q.y, point.z - q.z);
}
#pragma code_seg()
