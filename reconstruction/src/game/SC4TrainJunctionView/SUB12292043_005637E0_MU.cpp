// flags: o2
// SC4TrainJunctionView: the quad of an arrow behind the end of a path
// (names inferred; the class is that of the integrated caller 0x564BE0)
struct cS3DVector3_005637E0
{
	float x, y, z;
	cS3DVector3_005637E0(float a, float b, float c) : x(a), y(b), z(c) {}
	cS3DVector3_005637E0(const cS3DVector3_005637E0 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_005637E0 operator+(const cS3DVector3_005637E0 &o) const { return cS3DVector3_005637E0(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_005637E0 operator*(float s) const { return cS3DVector3_005637E0(x * s, y * s, z * s); }
	// moves the point on the ground plane; the binary leaves y alone (one store of ahead.y at 0x00563827)
	void AddXZ(const cS3DVector3_005637E0 &o) { x += o.x; z += o.z; }
	cS3DVector3_005637E0 &operator-=(const cS3DVector3_005637E0 &o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
};
struct tPathVertex_005637E0 { float x, y, z, u, v; };
class cISTETerrain_005637E0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual float GetAltitude(float x, float z);   // +0x34
};
extern float DAT_00b0a134_005637E0;   // 3.0, extra height of one key group
extern cISTETerrain_005637E0 *DAT_00b43cf4_005637E0;
extern cS3DVector3_005637E0 DAT_00b229b8[4][4];   // direction of travel by entry and exit edge
class SC4TrainJunctionView_005637E0
{
public:
	void MakeArrow(tPathVertex_005637E0 *vertices, const cS3DVector3_005637E0 &position, unsigned char entryEdge, unsigned char exitEdge, int unused1, int unused2, unsigned long key);
	char pad_0x00[0x18];
	float mHeightOffset;   // +0x18
};
#pragma code_seg(".text$005637E0")
void SC4TrainJunctionView_005637E0::MakeArrow(tPathVertex_005637E0 *vertices, const cS3DVector3_005637E0 &position, unsigned char entryEdge, unsigned char exitEdge, int unused1, int unused2, unsigned long key)
{
	const cS3DVector3_005637E0 &edge = DAT_00b229b8[entryEdge][exitEdge];
	cS3DVector3_005637E0 direction(edge.x, 0.0f, edge.z);
	cS3DVector3_005637E0 right(-direction.z, 0.0f, direction.x);
	cS3DVector3_005637E0 ahead(position);
	ahead.AddXZ(direction * 12.0f);
	float height = DAT_00b43cf4_005637E0->GetAltitude(ahead.x, ahead.z);
	if (ahead.y > height)
		height = ahead.y;
	height += mHeightOffset;
	if ((key & 0xf000000) == 0x7000000)
		height += DAT_00b0a134_005637E0;

	cS3DVector3_005637E0 corner = position + right * 12.0f * 0.5f;
	vertices[0].x = corner.x;
	vertices[0].y = height;
	vertices[0].z = corner.z;
	vertices[0].u = 0.0f;
	vertices[0].v = 0.0f;

	cS3DVector3_005637E0 end = corner + direction * 12.0f;
	vertices[1].x = end.x;
	vertices[1].y = height;
	vertices[1].z = end.z;
	vertices[1].u = 0.0f;
	vertices[1].v = 1.0f;

	end -= right * 12.0f;
	vertices[2].x = end.x;
	vertices[2].y = height;
	vertices[2].z = end.z;
	vertices[2].u = 1.0f;
	vertices[2].v = 1.0f;

	end -= direction * 12.0f;
	vertices[3].x = end.x;
	vertices[3].y = height;
	vertices[3].z = end.z;
	vertices[3].u = 1.0f;
	vertices[3].v = 0.0f;
}
#pragma code_seg()
