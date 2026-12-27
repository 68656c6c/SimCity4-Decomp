extern float gDefaultComponent_007D5030;   // 0x00B4E324, the value a new vector gets
#include <new>
#include <stdlib.h>
struct cS3DVector3_007D5030
{
	cS3DVector3_007D5030() { Fill(gDefaultComponent_007D5030); }
	cS3DVector3_007D5030(float x, float y, float z) { component[0] = x; component[1] = y; component[2] = z; }
	// (as in the matched 0x005A8ED0: the value is read again for every component)
	void Fill(const float &value) { for (int i = 0; i < 3; ++i) component[i] = value; }
	float component[3];
};

struct cS3DBoundingBox_007D5030
{
	bool IsEmpty() const { return min[0] > max[0]; }
	float min[3];
	float max[3];
};

struct sRenderState_007D5030
{
	sRenderState_007D5030() : bits(0), field_0x04(0) {}
	unsigned int bits;
	unsigned int field_0x04;
};

class cMeshData_007D5030;
class cS3DColor_007D5030;

class cS3DMeshBuilder_007D5030
{
public:
	cS3DMeshBuilder_007D5030();                                                // 0x008012F0
	~cS3DMeshBuilder_007D5030();
	void Reset();                                                     // 0x00801660
	cS3DMeshBuilder_007D5030 &SetScale(const cS3DVector3_007D5030 &value);              // 0x00800F80, sets +0x0c
	cS3DMeshBuilder_007D5030 &SetColor(const cS3DColor_007D5030 &color);                // 0x00800F60, sets +0x24
	cMeshData_007D5030 *Mesh();                                                // 0x00801140
private:
	char pad_0x00[0x3c];                                              // TODO(layout): members are in the source of 0x008012F0
};

void GetBoxCorners_007D5030(const cS3DBoundingBox_007D5030 &box, cS3DVector3_007D5030 *corners); // 0x00800FA0
void AddBoxLines_007D5030(cS3DMeshBuilder_007D5030 *builder, const cS3DVector3_007D5030 *corners);   // 0x008014D0

class SC4DrawContext_007D5030
{
public:
	void DrawBoundingBox(const cS3DBoundingBox_007D5030 &box, const cS3DColor_007D5030 &color);
	void SetRenderState_007D5030(const sRenderState_007D5030 &state);                   // 0x007D4530
	void RenderMesh_007D5030(cMeshData_007D5030 *mesh);                                 // 0x007D4A80
};

// The original has three function-local statics (state, a flag, builder). They are spelled out here (guard,
// constructor, atexit) because the build binds the compiler's name _$E2 for the exit function elsewhere.
extern unsigned int lineStateGuard_007D5030;            // 0x00B4E320, one bit per static
extern sRenderState_007D5030 lineState_007D5030;                 // 0x00B4E318
extern bool isLineStateSet_007D5030;                    // 0x00B4E314
extern cS3DMeshBuilder_007D5030 lineBuilder_007D5030;            // 0x00B4E2D8
void __cdecl Dtor_00A7EB20_007D5030();                  // destroys the builder

#pragma code_seg(".text$007D5030")
void SC4DrawContext_007D5030::DrawBoundingBox(const cS3DBoundingBox_007D5030 &box, const cS3DColor_007D5030 &color)
{
	if (!(lineStateGuard_007D5030 & 1))
	{
		lineStateGuard_007D5030 |= 1;
		new (&lineState_007D5030) sRenderState_007D5030;
	}
	if (!isLineStateSet_007D5030)
	{
		isLineStateSet_007D5030 = true;
		lineState_007D5030.bits = 0x20a8197;
		lineState_007D5030.field_0x04 = 0x1e1fe3ff;
	}
	if (!(lineStateGuard_007D5030 & 2))
	{
		lineStateGuard_007D5030 |= 2;
		new (&lineBuilder_007D5030) cS3DMeshBuilder_007D5030;
		atexit(Dtor_00A7EB20_007D5030);
	}
	if (!box.IsEmpty())
	{
		lineBuilder_007D5030.Reset();
		lineBuilder_007D5030.SetScale(cS3DVector3_007D5030(0.25f, 0.5f, 1.0f));
		lineBuilder_007D5030.SetColor(color);
		cS3DVector3_007D5030 corners[8];
		GetBoxCorners_007D5030(box, corners);
		AddBoxLines_007D5030(&lineBuilder_007D5030, corners);
		SetRenderState_007D5030(lineState_007D5030);
		RenderMesh_007D5030(lineBuilder_007D5030.Mesh());
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
