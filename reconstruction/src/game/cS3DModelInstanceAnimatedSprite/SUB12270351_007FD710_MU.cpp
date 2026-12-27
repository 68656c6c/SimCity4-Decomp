// Picks a four-cornered shape: tests the ray against the two triangles of its quad.
extern float DAT_00b4e65c_007FD710;   // the value a vector starts with

struct cS3DVector3_007FD710
{
	cS3DVector3_007FD710() : x(DAT_00b4e65c_007FD710), y(DAT_00b4e65c_007FD710), z(DAT_00b4e65c_007FD710) {}
	cS3DVector3_007FD710(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_007FD710 &operator=(const cS3DVector3_007FD710 &src) { x = src.x; y = src.y; z = src.z; return *this; }

	float x, y, z;
};

struct tQuadVertex_007FD710
{
	float x, y, z;
	float field_0x0c, field_0x10, field_0x14;
};

bool __cdecl FUN_007f6af0_007FD710(int ray, cS3DVector3_007FD710 *corner0, cS3DVector3_007FD710 *corner1, cS3DVector3_007FD710 *corner2);

// (the names and the sizes around the vertices are guesses: the function enters through a second base, with
// the vertices 0x94 bytes before it)
class cQuadShapeBase_007FD710
{
public:
	virtual void vfn_0x00_007FD710();

	char pad_0x04[0x24 - 0x04];
	tQuadVertex_007FD710 vertices[4];   // 0x94 before the second base
	char pad_0x84[0xb8 - 0x84];
};

class cIPickable_007FD710
{
public:
	virtual bool Pick(int ray);
};

class cQuadShape_007FD710 : public cQuadShapeBase_007FD710, public cIPickable_007FD710
{
public:
	virtual bool Pick(int ray);
};

#pragma code_seg(".text$007FD710")
bool cQuadShape_007FD710::Pick(int ray)
{
	cS3DVector3_007FD710 corners[4];
	for (int i = 0; i != 4; i++)
		corners[i] = cS3DVector3_007FD710(vertices[i].x, vertices[i].y, vertices[i].z);
	if (FUN_007f6af0_007FD710(ray, &corners[0], &corners[1], &corners[2]))
		return true;
	return FUN_007f6af0_007FD710(ray, &corners[2], &corners[3], &corners[0]);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
