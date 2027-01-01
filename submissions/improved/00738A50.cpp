// cSTEOverlayManager::Render: collects the visible terrain overlays and draws their decals and shadows with the inverse of the view transform.
#include <vector>
#include "gzcom.h"

extern const float DAT_00b4b3c8;                     // 0.0f, set at start-up
struct cS3DVector4
{
	float x, y, z, w;

	cS3DVector4() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8), w(DAT_00b4b3c8) {}   // 0x004B8860
	cS3DVector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
	cS3DVector4(const cS3DVector4 &o) : x(o[0]), y(o[1]), z(o[2]), w(o[3]) {}
	cS3DVector4 &operator=(const cS3DVector4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
	cS3DVector4 operator-() const { cS3DVector4 r; r[0] = -(*this)[0]; r[1] = -(*this)[1]; r[2] = -(*this)[2]; r[3] = -(*this)[3]; return r; }
	float &operator[](int i) { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
	const float &operator[](int i) const { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
};
// The inverse below has the structure of SVL, the Simple Vector Library by Andrew Willmott: the product of three 4-vectors
// takes each component as DotProduct(column, CrossProduct(column, column)) with alternating signs, the inverse is the transposed matrix of
// these products divided by the determinant. Recognised from memory; no SVL source was copied or looked at.
// Confirmed by the bytes: four signed products, three 2x2 minors per component kept in one 12-byte object, the determinant from the
// first row, 16 quotients in one block. Not confirmed: the class interfaces. Reading a member by name or by subscript was
// chosen by the score.
struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8) {}
	cS3DVector3(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	cS3DVector3(const cS3DVector3 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3 CrossProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float DotProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
// The vector normal to three others
__forceinline cS3DVector4 Cross(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c)
{
	cS3DVector4 result;
	result[0] = DotProduct(cS3DVector3(a[1], b[1], c[1]), CrossProduct(cS3DVector3(a[2], b[2], c[2]), cS3DVector3(a[3], b[3], c[3])));
	result[1] = -DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[2], b[2], c[2]), cS3DVector3(a[3], b[3], c[3])));
	result[2] = DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[3], b[3], c[3])));
	result[3] = -DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[2], b[2], c[2])));
	return result;
}
// codegen-only: __forceinline on Cross and on the members below; plain they stay calls, the binary has none.
struct cS3DMatrix4
{
	cS3DVector4 rows[4];

	__forceinline cS3DMatrix4() {}
	__forceinline cS3DMatrix4(const float (&m)[16])
	{
		rows[0] = cS3DVector4(m[0], m[1], m[2], m[3]);
		rows[1] = cS3DVector4(m[4], m[5], m[6], m[7]);
		rows[2] = cS3DVector4(m[8], m[9], m[10], m[11]);
		rows[3] = cS3DVector4(m[12], m[13], m[14], m[15]);
	}
	__forceinline cS3DMatrix4 &operator=(const cS3DMatrix4 &other)
	{
		rows[0].x = other.rows[0][0];
		rows[0].y = other.rows[0][1];
		rows[0].z = other.rows[0][2];
		rows[0].w = other.rows[0][3];
		rows[1].x = other.rows[1][0];
		rows[1].y = other.rows[1][1];
		rows[1].z = other.rows[1][2];
		rows[1].w = other.rows[1][3];
		rows[2].x = other.rows[2][0];
		rows[2].y = other.rows[2][1];
		rows[2].z = other.rows[2][2];
		rows[2].w = other.rows[2][3];
		rows[3].x = other.rows[3][0];
		rows[3].y = other.rows[3][1];
		rows[3].z = other.rows[3][2];
		rows[3].w = other.rows[3][3];
		return *this;
	}
	__forceinline void Invert()
	{
		cS3DMatrix4 m;
		m.rows[0] = Cross(rows[1], rows[2], rows[3]);
		m.rows[1] = -Cross(rows[0], rows[2], rows[3]);
		m.rows[2] = Cross(rows[0], rows[1], rows[3]);
		m.rows[3] = -Cross(rows[0], rows[1], rows[2]);
		float determinant = rows[0].x * m.rows[0].x + rows[0].y * m.rows[0].y + rows[0].z * m.rows[0].z + rows[0].w * m.rows[0].w;
		float inverse[16] = {
			m.rows[0][0] / determinant, m.rows[1][0] / determinant, m.rows[2][0] / determinant, m.rows[3][0] / determinant,
			m.rows[0][1] / determinant, m.rows[1][1] / determinant, m.rows[2][1] / determinant, m.rows[3][1] / determinant,
			m.rows[0][2] / determinant, m.rows[1][2] / determinant, m.rows[2][2] / determinant, m.rows[3][2] / determinant,
			m.rows[0][3] / determinant, m.rows[1][3] / determinant, m.rows[2][3] / determinant, m.rows[3][3] / determinant };
		*this = cS3DMatrix4(inverse);
	}
};

struct tDriverCaps
{
	char pad_0x00[0x13c];
	bool supportsShadows;                            // +0x13c
	char pad_0x13d[0x15c - 0x13d];
	bool supportsDecals;                             // +0x15c
	char pad_0x15d[0x17c - 0x15d];
	bool supportsFullShadows;                        // +0x17c
	char pad_0x17d[0x39c - 0x17d];
	bool field_0x39c;
};
struct tDriverHolder
{
	char pad_0x00[0xc];
	tDriverCaps *caps;                               // +0x0c
};
class SC4DrawContext
{
public:
	void ResetModelViewTransform();                       // 0x007D2D20
	void GetModelViewTransform(cS3DMatrix4 *transform);   // 0x007D2730
	void ClearTexTransform(int stage);                    // 0x007D4420
	void SetDepthOffset(int offset);                      // 0x007D4480

	char pad_0x00[0x30];
	cIGZUnknown *driver;                             // +0x30
	char pad_0x34[4];
	tDriverHolder *holder;                           // +0x38
	char pad_0x3c[0xbc - 0x3c];
	int depthOffset;                                 // +0xbc
};
class cSTEVertBufExtn
{
public:
	void Release();                                  // 0x0075CA90
};
cSTEVertBufExtn *GetVertexBufferExtension(cIGZUnknown *driver);   // 0x0075CD40

struct tOverlay                                      // 0xB4 bytes
{
	int next;
	char pad_0x04[0xb4 - 4];
};
class cSTEOverlayManager
{
public:
	void CollectVisible(std::vector<int> &indices);   // 0x00738390
	void DrawDecals(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<int> &indices);         // 0x00736790
	void DrawShadows(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<int> &indices);        // 0x00736BF0
	void DrawShadowsRough(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<int> &indices);   // 0x00737870
	void Render(SC4DrawContext *context);

	char pad_0x00[0x15];
	bool isStatic;                                   // +0x15
	char pad_0x16[2];
	int detail;                                      // +0x18
	char pad_0x1c[4];
	bool usesQuadTree;                               // +0x20
	char pad_0x21[0x94 - 0x21];
	cSTEVertBufExtn *vertexBuffer;                   // +0x94
	std::vector<tOverlay> overlays;                  // +0x98
};

#pragma code_seg(".text$00738A50")
void cSTEOverlayManager::Render(SC4DrawContext *context)
{
	if (isStatic && context->holder->caps->field_0x39c)
		return;

	cS3DMatrix4 transform;
	context->ResetModelViewTransform();
	context->GetModelViewTransform(&transform);
	transform.Invert();
	int depthOffset = context->depthOffset;

	static std::vector<int> visible;
	if (!isStatic && usesQuadTree)
		CollectVisible(visible);
	else
	{
		visible.clear();
		for (uint32_t i = 0; i < overlays.size(); ++i)
		{
			if (overlays[i].next == -1)
				visible.push_back(i);
		}
	}

	vertexBuffer = GetVertexBufferExtension(context->driver);
	if (!visible.empty())
	{
		if (context->holder->caps->supportsDecals)
			DrawDecals(transform, context, visible);
		if (!visible.empty())
		{
			if (context->holder->caps->supportsShadows)
			{
				if (detail > 2 && context->holder->caps->supportsFullShadows)
					DrawShadows(transform, context, visible);
				else
					DrawShadowsRough(transform, context, visible);
			}
		}
	}
	context->ClearTexTransform(0);
	context->SetDepthOffset(depthOffset);
	if (vertexBuffer)
	{
		vertexBuffer->Release();
		vertexBuffer = 0;
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// improves: 00738A50
// submitted: alfrothull; model claude-opus-5-6
// improves: 00738A50
