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
	cS3DVector4 &operator=(const cS3DVector4 &o) { const float ax = o.x, ay = o.y, az = o.z, aw = o.w; x = ax; y = ay; z = az; w = aw; return *this; }
	cS3DVector4 operator-() const { const float nx = -x, ny = -y, nz = -z, nw = -w; cS3DVector4 result; result.x = nx; result.y = ny; result.z = nz; result.w = nw; return result; }
	float &operator[](int i) { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
	const float & operator[](int i) const { switch (i) { case 0: return x; case 1: return y; case 2: return z; default: return w; } }
};
// The inverse has the structure of SVL, the Simple Vector Library by Andrew Willmott, as in the draft of 00738A50: recognised from memory,
// no SVL source was copied or looked at. Each component of the 4-D cross product is DotProduct(column, CrossProduct(column, column)).
// Not confirmed by the binary: the class interfaces. Reading by name or by subscript was chosen by the score.
// codegen-only, chosen because they decide the order of x87 operands and change nothing else: which element is read by name and which by
// subscript, operator[] as a switch that returns a reference, the reference parameters of the 3-vector constructor, and the values that are
// read into names first and then stored (copy constructor, assignment and negation of the 4-vector, rows of the matrix assignment and of the
// constructor from 16 floats, the column number in SetColumn, the small names in UnitFloatToByte and Reciprocal). cl orders the operands by
// the number of names in the whole function and in front of the place; these forms give the numbers the binary needs.
struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() : x(DAT_00b4c7c0), y(DAT_00b4c7c0), z(DAT_00b4c7c0) {}
	cS3DVector3(const float &x_, const float &y_, const float &z_) { x = x_; y = y_; z = z_; }
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
};
inline cS3DVector3 CrossProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return cS3DVector3(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
}
inline float DotProduct(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
// The vector normal to three others
__forceinline cS3DVector4 Cross(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c)
{
	cS3DVector4 result;
	result[0] = DotProduct(cS3DVector3(a.y, b[1], c[1]), CrossProduct(cS3DVector3(a.z, b[2], c[2]), cS3DVector3(a.w, b[3], c[3])));
	result[1] = -DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[2], b[2], c[2]), cS3DVector3(a[3], b[3], c[3])));
	result[2] = DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[3], b[3], c[3])));
	result[3] = -DotProduct(cS3DVector3(a[0], b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[2], b[2], c[2])));
	return result;
}
// codegen-only: the same function a second time for the third and fourth product: a.x by name, all others by subscript. The binary shows
// only the operand order.
__forceinline cS3DVector4 CrossByName(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c)
{
	cS3DVector4 result;
	result[0] = DotProduct(cS3DVector3(a[1], b[1], c[1]), CrossProduct(cS3DVector3(a[2], b[2], c[2]), cS3DVector3(a[3], b[3], c[3])));
	result[1] = -DotProduct(cS3DVector3(a.x, b[0], c[0]), CrossProduct(cS3DVector3(a[2], b[2], c[2]), cS3DVector3(a[3], b[3], c[3])));
	result[2] = DotProduct(cS3DVector3(a.x, b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[3], b[3], c[3])));
	result[3] = -DotProduct(cS3DVector3(a.x, b[0], c[0]), CrossProduct(cS3DVector3(a[1], b[1], c[1]), cS3DVector3(a[2], b[2], c[2])));
	return result;
}
struct cS3DMatrix4
{
	cS3DVector4 rows[4];

	__forceinline cS3DMatrix4() {}
	__forceinline cS3DMatrix4(const cS3DVector4 &a, const cS3DVector4 &b, const cS3DVector4 &c, const cS3DVector4 &d)
	{
		rows[0].x = a.x;
		rows[0].y = a.y;
		rows[0].z = a.z;
		rows[0].w = a.w;
		rows[1].x = b.x;
		rows[1].y = b.y;
		rows[1].z = b.z;
		rows[1].w = b.w;
		rows[2].x = c.x;
		rows[2].y = c.y;
		rows[2].z = c.z;
		rows[2].w = c.w;
		rows[3].x = d.x;
		rows[3].y = d.y;
		rows[3].z = d.z;
		rows[3].w = d.w;
	}
	__forceinline cS3DMatrix4(const float (&m)[16])
	{
		const cS3DVector4 row0(m[0], m[1], m[2], m[3]);
		const cS3DVector4 row1(m[4], m[5], m[6], m[7]);
		const cS3DVector4 row2(m[8], m[9], m[10], m[11]);
		const cS3DVector4 row3(m[12], m[13], m[14], m[15]);
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
		rows[3] = row3;
	}
	__forceinline void SetIdentity()
	{
		SetColumn(0, cS3DVector4(1.0f, 0.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector4(0.0f, 1.0f, 0.0f, 0.0f));
		SetColumn(2, cS3DVector4(0.0f, 0.0f, 1.0f, 0.0f));
		SetColumn(3, cS3DVector4(0.0f, 0.0f, 0.0f, 1.0f));
	}
	// codegen-only: __forceinline; plain it stays a call here, the binary has none.
	__forceinline void SetColumn(int i, const cS3DVector4 &v) { const int column = i; rows[0][column] = v[0]; rows[1][column] = v[1]; rows[2][column] = v[2]; rows[3][column] = v[3]; }
	__forceinline cS3DMatrix4 &operator=(const cS3DMatrix4 &other)
	{
		const cS3DVector4 &row0 = other.rows[0], &row1 = other.rows[1], &row2 = other.rows[2], &row3 = other.rows[3];
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
		rows[3] = row3;
		return *this;
	}
	__forceinline void Invert()
	{
		cS3DVector4 a, b, c, d;
		a = Cross(rows[1], rows[2], rows[3]);
		b = -Cross(rows[0], rows[2], rows[3]);
		c = CrossByName(rows[0], rows[1], rows[3]);
		d = -CrossByName(rows[0], rows[1], rows[2]);
		float determinant = rows[0][0] * a.x + rows[0][1] * a.y + rows[0][2] * a.z + rows[0][3] * a.w;
		float inverse[16] = {
			a[0] / determinant, b[0] / determinant, c[0] / determinant, d[0] / determinant,
			a[1] / determinant, b[1] / determinant, c[1] / determinant, d[1] / determinant,
			a[2] / determinant, b[2] / determinant, c[2] / determinant, d[2] / determinant,
			a[3] / determinant, b[3] / determinant, c[3] / determinant, d[3] / determinant };
		*this = cS3DMatrix4(inverse);
	}
};
// codegen-only: [0][0] of the first matrix by subscript, all other elements by name; it decides the order of the additions in row 0.
__forceinline cS3DMatrix4 operator*(const cS3DMatrix4 &a, const cS3DMatrix4 &b)
{
	return cS3DMatrix4(
		cS3DVector4((b.rows[0].x * a.rows[0][0] + b.rows[1].x * a.rows[0].y + b.rows[2].x * a.rows[0].z + b.rows[3].x * a.rows[0].w),
			(b.rows[0].y * a.rows[0][0] + b.rows[1].y * a.rows[0].y + b.rows[2].y * a.rows[0].z + b.rows[3].y * a.rows[0].w),
			(b.rows[0].z * a.rows[0][0] + b.rows[1].z * a.rows[0].y + b.rows[2].z * a.rows[0].z + b.rows[3].z * a.rows[0].w),
			(b.rows[0].w * a.rows[0][0] + b.rows[1].w * a.rows[0].y + b.rows[2].w * a.rows[0].z + b.rows[3].w * a.rows[0].w)),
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
	const uint32_t fraction = bits >> 8;
	const uint8_t result = (uint8_t)(bits - fraction);
	return result;
}
inline float Reciprocal(float value) { const float one = 1.0f; const float result = one / value; return result; }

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
#pragma code_seg(".text$00757650")
bool cSTETerrainView3D::DrawGrid(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer)
{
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
	context->SetTexture(texture, 0);
	context->SetTexCoord(1, 7, 0);
	context->SetTexWrapModes(3, 3, 0);

	cS3DMatrix4 transform;
	context->ResetModelViewTransform();
	context->GetModelViewTransform(&transform);
	transform.Invert();
	cS3DMatrix4 projection;
	projection.SetIdentity();
	const float textureScale = DAT_00b0d72c;
	projection.rows[0][0] = textureScale;
	projection.rows[1][1] = 0.0f;
	projection.rows[2][1] = textureScale;
	cRZRect cells(0, 0, gVertexCountX, gVertexCountZ);
	context->SetTexTransform4(transform * projection, 0);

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
			float height = ground - water - 2.0f;
			uint32_t alpha;
			if (height >= 2.0f)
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
	context->ClearTexTransform(0);
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// submitted: 68656c6c; model claude-opus-5-6
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 00757650
