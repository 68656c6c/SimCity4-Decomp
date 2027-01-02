// cSTETerrainView3D::DrawGrid: draws the grid texture over the visible terrain cells; it is projected from above through the inverse of
// the view transform and fades out towards the water: transparent up to 2 m above its surface, opaque from 4 m.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern const float DAT_00b4c7c0;                     // 0.0f, set at start-up
static float DAT_00b0d72c = 0.0625f;                 // cells per metre

struct cS3DVector4
{
	float x, y, z, w;

	cS3DVector4() : x(DAT_00b4c7c0), y(DAT_00b4c7c0), z(DAT_00b4c7c0), w(DAT_00b4c7c0) {}   // 0x004B8860
	cS3DVector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	cS3DVector4(const cS3DVector4 &o) { const float ax = o.x, ay = o.y, az = o.z, aw = o.w; x = ax; y = ay; z = az; w = aw; }
	cS3DVector4 &operator=(const cS3DVector4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
	cS3DVector4 operator-() const { return cS3DVector4(-x, -y, -z, -w); }
	float &operator[](int i) { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
	const float &operator[](int i) const { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
};
// The inverse has the structure of SVL, the Simple Vector Library by Andrew Willmott, as in the draft of 00738A50: recognised from memory,
// no SVL source was copied or looked at. Each component of the 4-D cross product is DotProduct(column, CrossProduct(column, column)).
// Not confirmed by the binary: the class interfaces. Reading by name or by subscript was chosen by the score.
// codegen-only, chosen because they decide the order of x87 operands and change nothing else: operator[] as a switch that returns a
// reference, vector copies that read all values before they store them, the named result of CrossProduct, the cofactors collected in a
// matrix of their own and read through operator(), the matrix assignment element by element, and the two places where Cross and the
// determinant read an element by name or subscript. The order follows the number of values cl has named before each place.
// __forceinline: without it cl calls these functions, the binary has no such calls.
struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(DAT_00b4c7c0), y(DAT_00b4c7c0), z(DAT_00b4c7c0) {}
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
	column1 = cS3DVector3(a.y, b[1], c[1]);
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
		rows[0] = cS3DVector4(m[0], m[1], m[2], m[3]);
		rows[1] = cS3DVector4(m[4], m[5], m[6], m[7]);
		rows[2] = cS3DVector4(m[8], m[9], m[10], m[11]);
		rows[3] = cS3DVector4(m[12], m[13], m[14], m[15]);
	}
	void SetIdentity()
	{
		SetColumn(0, cS3DVector4(1.0f, 0.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector4(0.0f, 1.0f, 0.0f, 0.0f));
		SetColumn(2, cS3DVector4(0.0f, 0.0f, 1.0f, 0.0f));
		SetColumn(3, cS3DVector4(0.0f, 0.0f, 0.0f, 1.0f));
	}
	float &operator()(int row, int column) { return rows[row][column]; }
	const float &operator()(int row, int column) const { return rows[row][column]; }
	void SetColumn(int i, const cS3DVector4 &v) { (*this)(0, i) = v[0]; (*this)(1, i) = v[1]; (*this)(2, i) = v[2]; (*this)(3, i) = v[3]; }
	__forceinline cS3DMatrix4 &operator=(const cS3DMatrix4 &other)
	{
		rows[0][0] = other.rows[0][0];
		rows[0][1] = other.rows[0][1];
		rows[0][2] = other.rows[0][2];
		rows[0][3] = other.rows[0][3];
		rows[1][0] = other.rows[1][0];
		rows[1][1] = other.rows[1][1];
		rows[1][2] = other.rows[1][2];
		rows[1][3] = other.rows[1][3];
		rows[2][0] = other.rows[2][0];
		rows[2][1] = other.rows[2][1];
		rows[2][2] = other.rows[2][2];
		rows[2][3] = other.rows[2][3];
		rows[3][0] = other.rows[3][0];
		rows[3][1] = other.rows[3][1];
		rows[3][2] = other.rows[3][2];
		rows[3][3] = other.rows[3][3];
		return *this;
	}
};
__forceinline cS3DMatrix4 operator*(const cS3DMatrix4 &a, const cS3DMatrix4 &b)
{
	return cS3DMatrix4(
		cS3DVector4((b.rows[0].x * a.rows[0].x + b.rows[1].x * a.rows[0].y + b.rows[2].x * a.rows[0].z + b.rows[3].x * a.rows[0].w),
			(b.rows[0].y * a.rows[0].x + b.rows[1].y * a.rows[0].y + b.rows[2].y * a.rows[0].z + b.rows[3].y * a.rows[0].w),
			(b.rows[0].z * a.rows[0].x + b.rows[1].z * a.rows[0].y + b.rows[2].z * a.rows[0].z + b.rows[3].z * a.rows[0].w),
			(b.rows[0].w * a.rows[0].x + b.rows[1].w * a.rows[0].y + b.rows[2].w * a.rows[0].z + b.rows[3].w * a.rows[0].w)),
		cS3DVector4((b.rows[0].x * a.rows[1].x + b.rows[1].x * a.rows[1].y + b.rows[2].x * a.rows[1].z + b.rows[3].x * a.rows[1].w),
			(b.rows[0].y * a.rows[1].x + b.rows[1].y * a.rows[1].y + b.rows[2].y * a.rows[1].z + b.rows[3].y * a.rows[1].w),
			(b.rows[0].z * a.rows[1].x + b.rows[1].z * a.rows[1].y + b.rows[2].z * a.rows[1].z + b.rows[3].z * a.rows[1].w),
			(b.rows[0].w * a.rows[1].x + b.rows[1].w * a.rows[1].y + b.rows[2].w * a.rows[1].z + b.rows[3].w * a.rows[1].w)),
		cS3DVector4((b.rows[0].x * a.rows[2].x + b.rows[1].x * a.rows[2].y + b.rows[2].x * a.rows[2].z + b.rows[3].x * a.rows[2].w),
			(b.rows[0].y * a.rows[2].x + b.rows[1].y * a.rows[2].y + b.rows[2].y * a.rows[2].z + b.rows[3].y * a.rows[2].w),
			(b.rows[0].z * a.rows[2].x + b.rows[1].z * a.rows[2].y + b.rows[2].z * a.rows[2].z + b.rows[3].z * a.rows[2].w),
			(b.rows[0].w * a.rows[2].x + b.rows[1].w * a.rows[2].y + b.rows[2].w * a.rows[2].z + b.rows[3].w * a.rows[2].w)),
		cS3DVector4((b.rows[0].x * a.rows[3].x + b.rows[1].x * a.rows[3].y + b.rows[2].x * a.rows[3].z + b.rows[3].x * a.rows[3].w),
			(b.rows[0].y * a.rows[3].x + b.rows[1].y * a.rows[3].y + b.rows[2].y * a.rows[3].z + b.rows[3].y * a.rows[3].w),
			(b.rows[0].z * a.rows[3].x + b.rows[1].z * a.rows[3].y + b.rows[2].z * a.rows[3].z + b.rows[3].z * a.rows[3].w),
			(b.rows[0].w * a.rows[3].x + b.rows[1].w * a.rows[3].y + b.rows[2].w * a.rows[3].z + b.rows[3].w * a.rows[3].w)));
}

struct cRZRect
{
	int left, top, right, bottom;
	// codegen-only: the binary has no trace of the zeros (they are overwritten before use).
	cRZRect() : left(0), top(0), right(0), bottom(0) {}
	cRZRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
struct cSC4PackedRenderState
{
	uint32_t field_0x00;
	uint32_t field_0x04;

	cSC4PackedRenderState() : field_0x00(0), field_0x04(0) {}
	void Set(int, int, int, int, int, int, int, int, int, int, int, float, int, int);   // 0x007D2B50
};
class cISGLDriver
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84();
	virtual void vfn_0x88(uint32_t, uint32_t);       // +0x88
};
struct tDriverCaps
{
	char pad_0x00[0x39c];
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
	void GetModelViewTransform(cS3DMatrix4 *transform);   // 0x007D2730
	void ResetModelViewTransform();                       // 0x007D2D20
	void SetTexture(uint32_t texture, int stage);         // 0x007D4070
	void SetTexWrapModes(int u, int v, int stage);        // 0x007D41E0
	void SetTexCoord(int, int, int stage);                // 0x007D4280
	void SetTexTransform4(const cS3DMatrix4 &transform, int stage);   // 0x007D4340
	void ClearTexTransform(int stage);                    // 0x007D4420
	void SetRenderState(const cSC4PackedRenderState &state);   // 0x007D4530

	char pad_0x00[0x30];
	cISGLDriver *driver;                             // +0x30
	char pad_0x34[4];
	tDriverHolder *holder;                           // +0x38
};
class cSTEVertBufExtn;
struct cSurfaceVertex                                // 0x20 bytes
{
	float x, y, z;
	uint8_t blue, green, red, alpha;                 // +0x0c
	float u, v, u2, v2;
};
struct tGridTexture
{
	uint32_t *texture;
};

extern int *gVisibleRowEnd;                          // 0x00B4C6D4
extern int *gVisibleRowStart;                        // 0x00B4C6D8
extern int gVertexCountX;                            // 0x00B4C74C
extern int gVertexCountZ;                            // 0x00B4C750
extern cSurfaceVertex *gTerrainVertices;             // 0x00B4C758
extern cSurfaceVertex *gWaterVertices;              // 0x00B4C75C

// 0 to 1 becomes 0 to 255, read from the mantissa
inline uint8_t UnitFloatToByte(float value)
{
	const uint32_t zeroBits = 0x47400000;
	const float shift = 49152.0f;
	value += shift;
	uint32_t bits = *reinterpret_cast<uint32_t *>(&value) - zeroBits;
	return (uint8_t)(bits - (bits >> 8));
}
inline float Reciprocal(float value) { return 1.0f / value; }

class cSTETerrainView3D
{
public:
	void DrawCells(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer, cRZRect cells);   // 0x007545C0
	void DrawCells(cRZRect cells, SC4DrawContext *context);   // 0x007541C0
	bool DrawGrid(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);

	char pad_0x00[0x88];
	tGridTexture *gridTexture;                       // +0x88
	char pad_0x8c[0xc];
	int firstVisibleRow;                             // +0x98
	int lastVisibleRow;                              // +0x9c
};
// codegen-only: this helper is inferred, the binary has no trace of it: its name, its border, __forceinline and that it also sets the cells.
// With the same lines written out in DrawGrid the registers of the loop over the vertices change.
__forceinline void SetGridTransform(SC4DrawContext *context, cRZRect &cells)
{
	cS3DMatrix4 transform;
	context->ResetModelViewTransform();
	context->GetModelViewTransform(&transform);
	{
		cS3DVector4 a = Cross(transform.rows[1], transform.rows[2], transform.rows[3]);
		cS3DVector4 b = -Cross(transform.rows[0], transform.rows[2], transform.rows[3]);
		cS3DVector4 c = Cross(transform.rows[0], transform.rows[1], transform.rows[3]);
		cS3DVector4 d = -Cross(transform.rows[0], transform.rows[1], transform.rows[2]);
		float determinant = transform.rows[0].x * a.x + transform.rows[0][1] * a.y + transform.rows[0][2] * a.z + transform.rows[0][3] * a.w;
		cS3DMatrix4 cofactors;
		cofactors.rows[0] = a;
		cofactors.rows[1] = b;
		cofactors.rows[2] = c;
		cofactors.rows[3] = d;
		float inverse[16] = {
			cofactors(0, 0) / determinant, cofactors(1, 0) / determinant, cofactors(2, 0) / determinant, cofactors(3, 0) / determinant,
			cofactors(0, 1) / determinant, cofactors(1, 1) / determinant, cofactors(2, 1) / determinant, cofactors(3, 1) / determinant,
			cofactors(0, 2) / determinant, cofactors(1, 2) / determinant, cofactors(2, 2) / determinant, cofactors(3, 2) / determinant,
			cofactors(0, 3) / determinant, cofactors(1, 3) / determinant, cofactors(2, 3) / determinant, cofactors(3, 3) / determinant };
		transform = cS3DMatrix4(inverse);
	}
	cS3DMatrix4 projection;
	projection.SetIdentity();
	const float textureScale = DAT_00b0d72c;
	projection.rows[0][0] = textureScale;
	projection.rows[1][1] = 0.0f;
	projection.rows[2][1] = textureScale;
	cells = cRZRect(0, 0, gVertexCountX, gVertexCountZ);
	context->SetTexTransform4(transform * projection, 0);
}
#pragma code_seg(".text$00757650")
bool cSTETerrainView3D::DrawGrid(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer)
{
	// codegen-only: that these constants have names is inferred from the operand order.
	const float fadeStart = 2.0f;
	const float fadeRange = 2.0f;
	const int stage = 0;
	const int wrapMode = 3;
	const uint32_t transparent = 0;
	const uint32_t opaque = 255;
	if (gridTexture == 0 || context->holder->caps->field_0x39c)
		return false;
	static cSC4PackedRenderState sState;
	static bool sStateIsSet = false;
	if (!sStateIsSet)
	{
		sState.Set(1, 0, 1, 0, 1, 1, 1, 3, 4, 5, -1, -1.0f, 1, -1);
		sStateIsSet = true;
	}
	context->SetRenderState(sState);
	uint32_t texture = *gridTexture->texture;
	context->SetTexture(texture, stage);
	context->SetTexCoord(1, 7, stage);
	context->SetTexWrapModes(wrapMode, wrapMode, stage);

	cRZRect cells;
	SetGridTransform(context, cells);

	for (int row = firstVisibleRow; row < lastVisibleRow; ++row)
	{
		int offset = row * gVertexCountX;
		int i = gVisibleRowStart[row] + offset;
		int last = gVisibleRowEnd[row] + offset;
		for (; i < last; ++i)
		{
			static const float sScale = Reciprocal(2.0f);
			float ground = gTerrainVertices[i].y;
			float water = gWaterVertices[i].y;
			float height = ground - water - fadeStart;
			uint32_t alpha;
			if (height >= fadeRange)
				alpha = opaque;
			else if (height < 0.0f)
				alpha = transparent;
			else
				alpha = UnitFloatToByte(height * sScale);
			gTerrainVertices[i].alpha = (uint8_t)alpha;
		}
	}

	context->driver->vfn_0x88(0, 1);
	if (vertexBuffer)
		DrawCells(context, vertexBuffer, cells);
	else
		DrawCells(cells, context);
	context->driver->vfn_0x88(1, 1);
	context->ClearTexTransform(stage);
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// submitted: 68656c6c; model claude-opus-5-6
// submitted: noratheexplora; model Claude Opus 5.6
