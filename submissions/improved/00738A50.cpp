// cSTEOverlayManager::Render: collects the visible terrain overlays and draws their decals and shadows with the inverse of the view transform.
#include <vector>
#include "gzcom.h"

extern const float DAT_00b4b3c8;                     // 0.0f, set at start-up
struct cS3DVector4
{
	float x, y, z, w;

	cS3DVector4() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8), w(DAT_00b4b3c8) {}   // 0x004B8860
	cS3DVector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	cS3DVector4(const cS3DVector4 &o) { const float ax = o.x, ay = o.y, az = o.z, aw = o.w; x = ax; y = ay; z = az; w = aw; }
	cS3DVector4 &operator=(const cS3DVector4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
	cS3DVector4 operator-() const { return cS3DVector4(-(*this)[0], -(*this)[1], -(*this)[2], -(*this)[3]); }
	float &operator[](int i) { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
	const float &operator[](int i) const { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
};
// The inverse has the structure of SVL, the Simple Vector Library by Andrew Willmott, as in the earlier draft: recognised from memory,
// no SVL source was copied or looked at. Cross and the vector and matrix classes follow the matched 0x00757650 (cSTETerrainView3D).
// Each component of the 4-D cross product is DotProduct(column, CrossProduct(column, column)); the inverse is the transposed matrix of
// these products times the reciprocal of the determinant.
// Not confirmed by the binary: the class interfaces and the helper TransposeScaled. That the reciprocal is a value of its own (an argument)
// is inferred from the order of the operands in the 16 quotients. Reading an element by name or by subscript was chosen by the score.
// codegen-only, chosen because they decide the order of x87 operands and change nothing else: operator[] of the 4-vector as a switch that
// returns a reference, vector copies that read all values before they store them, the named result of CrossProduct, the cofactors
// collected in a matrix of their own and read through operator(), and the matrix assignment element by element.
// __forceinline: without it cl calls these functions, the binary has no such calls.
// Left: the order of the two factors or terms in three places inside Cross (second and fourth product).
struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(DAT_00b4b3c8), y(DAT_00b4b3c8), z(DAT_00b4b3c8) {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { const float ax = o[0], ay = o[1], az = o[2]; (*this)[0] = ax; (*this)[1] = ay; (*this)[2] = az; return *this; }
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3 CrossProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	cS3DVector3 result(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
	return result;
}
inline float DotProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
// The vector normal to three others
__forceinline cS3DVector4 Cross(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c)
{
	cS3DVector3 column0, column1, column2, column3;
	column3 = cS3DVector3(a.w, b[3], c[3]);
	column2 = cS3DVector3(a.z, b[2], c[2]);
	column1 = cS3DVector3(a[1], b[1], c[1]);
	column0 = cS3DVector3(a[0], b[0], c[0]);
	cS3DVector4 result;
	result[0] = DotProduct(column1, CrossProduct(column2, column3));
	result[1] = -DotProduct(column0, CrossProduct(column2, column3));
	result[2] = DotProduct(column0, CrossProduct(column1, column3));
	result[3] = -DotProduct(column0, CrossProduct(column1, column2));
	return result;
}
struct cS3DMatrix4
{
	cS3DVector4 rows[4];

	__forceinline cS3DMatrix4() {}
	__forceinline cS3DMatrix4(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c, const cS3DVector4 &d)
	{
		rows[0] = a;
		rows[1] = b;
		rows[2] = c;
		rows[3] = d;
	}
	__forceinline cS3DMatrix4(const float (&m)[16])
	{
		rows[0][0] = m[0];
		rows[0][1] = m[1];
		rows[0][2] = m[2];
		rows[0][3] = m[3];
		rows[1][0] = m[4];
		rows[1][1] = m[5];
		rows[1][2] = m[6];
		rows[1][3] = m[7];
		rows[2][0] = m[8];
		rows[2][1] = m[9];
		rows[2][2] = m[10];
		rows[2][3] = m[11];
		rows[3][0] = m[12];
		rows[3][1] = m[13];
		rows[3][2] = m[14];
		rows[3][3] = m[15];
	}
	float &operator()(int row, int column) { return rows[row][column]; }
	const float &operator()(int row, int column) const { return rows[row][column]; }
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
	// The transposed matrix times scale, row by row
	__forceinline void TransposeScaled(float scale, float (&out)[16]) const
	{
		out[0] = (*this)(0, 0) * scale;
		out[1] = (*this)(1, 0) * scale;
		out[2] = (*this)(2, 0) * scale;
		out[3] = (*this)(3, 0) * scale;
		out[4] = (*this)(0, 1) * scale;
		out[5] = (*this)(1, 1) * scale;
		out[6] = (*this)(2, 1) * scale;
		out[7] = (*this)(3, 1) * scale;
		out[8] = (*this)(0, 2) * scale;
		out[9] = (*this)(1, 2) * scale;
		out[10] = (*this)(2, 2) * scale;
		out[11] = (*this)(3, 2) * scale;
		out[12] = (*this)(0, 3) * scale;
		out[13] = (*this)(1, 3) * scale;
		out[14] = (*this)(2, 3) * scale;
		out[15] = (*this)(3, 3) * scale;
	}
	__forceinline void Invert()
	{
		cS3DVector4 a = Cross(rows[1], rows[2], rows[3]);
		cS3DVector4 b = -Cross(rows[0], rows[2], rows[3]);
		cS3DVector4 c = Cross(rows[0], rows[1], rows[3]);
		cS3DVector4 d = -Cross(rows[0], rows[1], rows[2]);
		float determinant = rows[0].x * a.x + rows[0][1] * a.y + rows[0][2] * a.z + rows[0][3] * a.w;
		cS3DMatrix4 cofactors;
		cofactors.rows[0] = a;
		cofactors.rows[1] = b;
		cofactors.rows[2] = c;
		cofactors.rows[3] = d;
		float inverse[16];
		cofactors.TransposeScaled(1.0f / determinant, inverse);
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
// submitted: 68656c6c; model claude-opus-5-6
// improves: 00738A50
