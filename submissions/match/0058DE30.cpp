// The terrain pointer is read into a local between the fields of the result and the two call arguments;
// point.x is then read from memory again for the call, as in the original (0058DE3A, 0058DE3C).
struct cS3DVector2 { float x, y; };
struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
};
class cISTETerrain
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual float GetAltitude(float x, float z);         // +0x34
};
extern cISTETerrain *gTerrain_0058DE30;                           // 0x00B43CF8
class cSC4EffectsManager
{
public:
	cS3DVector3 SurfacePointTo3D(const cS3DVector2 &point);
};
#pragma code_seg(".text$0058DE30")
// The point on the terrain surface above a map position.
cS3DVector3 cSC4EffectsManager::SurfacePointTo3D(const cS3DVector2 &point)
{
	cS3DVector3 result;
	result.x = point.x;
	result.z = point.y;
	cISTETerrain *terrain = gTerrain_0058DE30;
	float z = point.y;
	float x = point.x;
	result.y = terrain->GetAltitude(x, z);
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
