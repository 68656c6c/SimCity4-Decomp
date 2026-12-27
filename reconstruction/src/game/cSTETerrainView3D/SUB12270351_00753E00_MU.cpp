typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct cS3DVector2_00753E00
{
	float m[2];

	cS3DVector2_00753E00() {}
	cS3DVector2_00753E00(float x, float y) { m[0] = x; m[1] = y; }
	float &operator[](int index) { return m[index]; }
	const float &operator[](int index) const { return m[index]; }
};

struct cTerrainVertex_00753E00
{
	float x;
	float y;
	float z;
	uint32_t color;
	float u;
	float v;
};

struct cTextureInfo_00753E00
{
	uint32_t mTexture;
};

struct cCamera_00753E00
{
	uint8_t pad_0x000[0x3BC];
	cS3DVector2_00753E00 mRayOrigin1;      // +0x3BC
	cS3DVector2_00753E00 mRayDirection1;   // +0x3C4
	cS3DVector2_00753E00 mRayOrigin2;      // +0x3CC
	cS3DVector2_00753E00 mRayDirection2;   // +0x3D4
};

class SC4DrawContext_00753E00
{
public:
	void SetDepthOffset(int offset);
	void SetTexEnvMode(int mode, int stage);
	void SetIndexBuffer(int count, const void *indices);
	void SetVertexBuffer(int format, int count, const cTerrainVertex_00753E00 *vertices);
	void SetTexture(uint32_t texture, int stage);
	void DrawPrimsIndexed(int primType, int first, int count);

	uint8_t pad_0x00[0x24];
	cCamera_00753E00 *mCamera;     // +0x24
	uint8_t pad_0x28[0x94];
	int mDepthOffset;     // +0xBC
};

extern int DAT_00b4c744_00753E00;                  // last vertex along x
extern int DAT_00b4c748_00753E00;                  // last vertex along z
extern int DAT_00b4c74c_00753E00;                  // vertices along x
extern int DAT_00b4c750_00753E00;                  // vertices along z
extern cTerrainVertex_00753E00 *gSideCliffs[4][3];  // 0x00B4C760, three strips for each side of the map, as in 0x007558B0
extern int DAT_00b4c70c_00753E00;                  // detail level
extern const void *DAT_00b4c6fc_00753E00;          // strip indices
extern int DAT_00b4c700_00753E00;                  // number of strip indices
extern cTextureInfo_00753E00 ***DAT_00b4c670_00753E00[];    // texture tables per detail level
extern float DAT_00b0d72c_00753E00;                // cells per world unit

bool __cdecl FUN_005d7420_00753E00(const cS3DVector2_00753E00 &origin1, const cS3DVector2_00753E00 &direction1, const cS3DVector2_00753E00 &origin2,
	const cS3DVector2_00753E00 &direction2, cS3DVector2_00753E00 &intersection);

// rounds through the mantissa of a float
inline int FloorToInt_00753E00(const float &value)
{
	float shifted = (value - 0.5f) + 12582912.0f;
	int result = reinterpret_cast<const int &>(shifted) - 0x4B400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

inline int CeilToInt_00753E00(const float &value)
{
	float shifted = (0.5f + value) + 12582912.0f;
	int result = reinterpret_cast<const int &>(shifted) - 0x4B400000;
	int previous = result - 1;
	if (value == (float)previous)
		result = previous;
	return result;
}

class cSTETerrainView3D_00753E00
{
public:
	bool DrawSideCliffs(SC4DrawContext_00753E00 *drawContext);

	uint8_t pad_0x00[0x5C];
	int mVisibleSide1;   // +0x5C
	int mVisibleSide2;   // +0x60
};

#pragma code_seg(".text$00753E00")
bool cSTETerrainView3D_00753E00::DrawSideCliffs(SC4DrawContext_00753E00 *drawContext)
{
	int textureIndices[3] = { 17, 16, 21 };
	cCamera_00753E00 *camera = drawContext->mCamera;
	int oldDepthOffset = drawContext->mDepthOffset;
	drawContext->SetDepthOffset(1);
	drawContext->SetTexEnvMode(1, 0);
	drawContext->SetIndexBuffer(DAT_00b4c700_00753E00, DAT_00b4c6fc_00753E00);

	for (int side = 0; side < 4; side++)
	{
		if (side != mVisibleSide1 && side != mVisibleSide2)
			continue;

		int axis = side & 1;
		cS3DVector2_00753E00 origin;
		origin[0] = gSideCliffs[side][0][0].x;
		origin[1] = gSideCliffs[side][0][0].z;
		int lastVertex = axis ? DAT_00b4c748_00753E00 : DAT_00b4c744_00753E00;
		cS3DVector2_00753E00 direction;
		direction[0] = gSideCliffs[side][0][lastVertex].x - gSideCliffs[side][0][0].x;
		direction[1] = gSideCliffs[side][0][lastVertex].z - gSideCliffs[side][0][0].z;
		cS3DVector2_00753E00 near1;
		cS3DVector2_00753E00 near2;
		FUN_005d7420_00753E00(origin, direction, camera->mRayOrigin1, camera->mRayDirection1, near1);
		FUN_005d7420_00753E00(origin, direction, camera->mRayOrigin2, camera->mRayDirection2, near2);

		int first;
		int last;
		if (near1[axis] < near2[axis])
		{
			first = FloorToInt_00753E00(DAT_00b0d72c_00753E00 * near1[axis]);
			last = CeilToInt_00753E00(DAT_00b0d72c_00753E00 * near2[axis]);
		}
		else
		{
			first = FloorToInt_00753E00(DAT_00b0d72c_00753E00 * near2[axis]);
			last = CeilToInt_00753E00(DAT_00b0d72c_00753E00 * near1[axis]);
		}
		if (side == 1 || side == 2)
		{
			int oldFirst = first;
			first = lastVertex - last;
			last = lastVertex - oldFirst;
		}

		int vertexCount = axis ? DAT_00b4c750_00753E00 : DAT_00b4c74c_00753E00;
		int maxVertex = vertexCount - 1;
		if (first < 0)
			first = 0;
		else if (first > maxVertex)
			first = maxVertex;
		if (last > maxVertex)
			last = maxVertex;
		else if (last < 0)
			last = 0;

		for (int strip = 0; strip < 3; strip++)
		{
			drawContext->SetVertexBuffer(10, vertexCount + vertexCount, gSideCliffs[side][strip]);
			drawContext->SetTexture(DAT_00b4c670_00753E00[DAT_00b4c70c_00753E00][textureIndices[strip]][0]->mTexture, 0);

			// draw the runs in which the upper edge is above the lower one
			int runStart = -1;
			int i;
			for (i = first; i <= last; i++)
			{
				if (gSideCliffs[side][strip][i].y > gSideCliffs[side][strip][vertexCount + i].y)
				{
					if (runStart < 0)
					{
						runStart = i - 1;
						if (runStart < 0)
							runStart = 0;
					}
				}
				else if (runStart >= 0)
				{
					int triangleCount = (i - runStart) * 2;
					if (triangleCount > 0)
						drawContext->DrawPrimsIndexed(0, runStart * 6, triangleCount * 3);
					runStart = -1;
				}
			}
			if (runStart >= 0)
			{
				if (i > vertexCount - 1)
					i = vertexCount - 1;
				int triangleCount = (i - runStart) * 2;
				if (triangleCount > 0)
					drawContext->DrawPrimsIndexed(0, runStart * 6, triangleCount * 3);
			}
		}
	}
	drawContext->SetDepthOffset(oldDepthOffset);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
