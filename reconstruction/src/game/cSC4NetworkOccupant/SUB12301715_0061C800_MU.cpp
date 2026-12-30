#include <vector>

struct cS3DVector3_0061C800 { float x, y, z; };
struct cS3DVector2_0061C800 { float u, v; };
struct cColor_0061C800 { unsigned char b, g, r, a; };

struct cLitVertex_0061C800
{

	void SetPosition(float x, float y, float z) { position.x = x; position.y = y; position.z = z; }
	void SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { color.r = r; color.g = g; color.b = b; color.a = a; }

	cS3DVector3_0061C800 position;
	cColor_0061C800 color;
	cS3DVector2_0061C800 texCoord;
};

struct cLitTriangle_0061C800
{
	unsigned int texture;
	cLitVertex_0061C800 vertices[3];
};

class cSC4NetworkOccupant_0061C800 {
public:
	virtual void v000();
	virtual void v004();
	virtual void v008();
	virtual void v00c();
	virtual void v010();
	virtual void v014();
	virtual void v018();
	virtual void v01c();
	virtual void v020();
	virtual void v024();
	virtual void v028();
	virtual void v02c();
	virtual void v030();
	virtual void v034();
	virtual void v038();
	virtual void v03c();
	virtual void v040();
	virtual void v044();
	virtual void v048();
	virtual void v04c();
	virtual void v050();
	virtual void v054();
	virtual void v058();
	virtual void v05c();
	virtual void v060();
	virtual void v064();
	virtual void v068();
	virtual void v06c();
	virtual void v070();
	virtual void v074();
	virtual void v078();
	virtual void v07c();
	virtual void v080();
	virtual void v084();
	virtual void v088();
	virtual void v08c();
	virtual void v090();
	virtual void v094();
	virtual void v098();
	virtual void v09c();
	virtual void v0a0();
	virtual void v0a4();
	virtual void v0a8();
	virtual void v0ac();
	virtual void v0b0();
	virtual void v0b4();
	virtual void MarkLightingUpdateNeeded();
	virtual void v0bc();
	virtual void v0c0();
	virtual void v0c4();
	virtual void v0c8();
	virtual void v0cc();
	virtual void v0d0();
	virtual void v0d4();
	virtual void v0d8();
	virtual void v0dc();
	virtual void v0e0();
	virtual void v0e4();
	virtual void v0e8();
	virtual void v0ec();
	virtual void v0f0();
	virtual void v0f4();
	virtual void v0f8();
	virtual void v0fc();
	virtual void v100();
	virtual void v104();
	virtual void v108();
	virtual void v10c();
	virtual void v110();
	virtual void v114();
	virtual void v118();
	virtual void v11c();
	virtual void v120();
	virtual void v124();
	virtual void v128();
	virtual void v12c();
	virtual void v130();
	virtual void v134();
	virtual void v138();
	virtual void v13c();
	virtual void ComputeBounds(cS3DVector3_0061C800 *low, cS3DVector3_0061C800 *high);

	void AddTriangle(const cS3DVector3_0061C800 *vertices, const cS3DVector2_0061C800 *texCoords, const int *indices, unsigned int texture);
	char pad_0x04[0x118 - 4];
	std::vector<cLitTriangle_0061C800> triangles;
	cS3DVector3_0061C800 low, high;
};
// Appends one lit, white triangle with the given texture, then recomputes the bounds. The names are inferred.
#pragma code_seg(".text$0061C800")
void cSC4NetworkOccupant_0061C800::AddTriangle(const cS3DVector3_0061C800 *vertices, const cS3DVector2_0061C800 *texCoords, const int *indices, unsigned int texture)
{
	cLitTriangle_0061C800 triangle;
	triangle.texture = texture;
	for (int k = 0; k < 3; k++) {
		triangle.vertices[k].SetPosition(vertices[indices[k]].x, vertices[indices[k]].y, vertices[indices[k]].z);
		triangle.vertices[k].texCoord.u = texCoords[indices[k]].u;
		triangle.vertices[k].texCoord.v = texCoords[indices[k]].v;
		triangle.vertices[k].SetColor(0xff, 0xff, 0xff, 0xff);
	}
	triangles.push_back(triangle);
	ComputeBounds(&low, &high);
	MarkLightingUpdateNeeded();
}
#pragma code_seg()
