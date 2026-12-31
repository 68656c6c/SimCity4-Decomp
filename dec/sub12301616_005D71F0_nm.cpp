// Distance of a point from the line through "origin" along "direction".
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
inline float LengthSquared(const cS3DVector3 &v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

#pragma code_seg(".text$005D71F0")
float PointDistanceToRay(const cS3DVector3 &point, const cS3DVector3 &origin, const cS3DVector3 &direction)
{
	float t = ((point.x * direction.x + point.y * direction.y + point.z * direction.z)
		- (origin.x * direction.x + origin.y * direction.y + origin.z * direction.z)) / LengthSquared(direction);
	cS3DVector3 closest(t * direction.x + origin.x, t * direction.y + origin.y, t * direction.z + origin.z);
	float dz = point.z - closest.z;
	float dy = point.y - closest.y;
	float dx = point.x - closest.x;
	return (float)sqrt(dx * dx + dy * dy + dz * dz);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
