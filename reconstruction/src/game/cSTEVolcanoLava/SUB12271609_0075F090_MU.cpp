#include "cIGZBuffer.h"
#include "cSTETerrain.h"
// cSTEVolcanoLava_0075F090::PrepareForDisplay (0075F090): sets height, colour and opacity of the lava surface from the lava depth of
// every vertex, starts steam where lava meets water and sets the lava rectangle to the vertices that have lava.

struct tTerrainVertex_0075F090
{
	float height;
	uint8_t pad_0x04[0x20];
};
struct tSurfacePoint_0075F090
{
	float x, y, z;
	uint8_t blue, green, red, alpha;                         // +0x0c
	uint8_t pad_0x10[0x10];
};
// The image and its last row are set in 0x0075DF70, the other values are read in 0x0075DCE0.
extern cIGZBuffer *DAT_00b4d4f0_0075F090;                             // lava colours, one row per step of depth
extern int DAT_00b4c8c8_0075F090;                                     // last row of the image
extern float DAT_00b0d758_0075F090;                                   // rows per unit of depth
extern uint8_t DAT_00b0d768_0075F090;                                 // lowest opacity
extern float DAT_00b0d76c_0075F090;                                   // depth up to which the lava has the lowest opacity
extern float DAT_00b0d770_0075F090;                                   // depth from which the lava is opaque
extern float DAT_00b0d788_0075F090;                                   // lava depth from which steam rises over water

class cSTEVolcanoLava_0075F090
{
public:
	void PrepareForDisplay();

private:
	void UpdateSteamEffects_0075F090();                               // 0x0075EBD0
	void AddSteamEffect_0075F090(int x, int z);                       // 0x0075EF10

	// Inferred inline helper: the original forms the address of the surface point (0x75F21E) before it computes the row. That the
	// channels are three parameters was found by trying (one reference to the point gives other registers); 0x00776C30 calls
	// slot 0x7c of cIGZBuffer with three pointers in the same way.
	static void GetColorChannels_0075F090(uint32_t color, uint8_t *red, uint8_t *green, uint8_t *blue)
	{
		*red = (uint8_t)(color >> 16);
		*green = (uint8_t)(color >> 8);
		*blue = (uint8_t)color;
	}

	static void GetLavaColor_0075F090(float depth, uint8_t *red, uint8_t *green, uint8_t *blue)
	{
		int row = (int)(depth * DAT_00b0d758_0075F090);
		if (row < 0)
			row = 0;
		else if (row > DAT_00b4c8c8_0075F090)
			row = DAT_00b4c8c8_0075F090;
		uint32_t color = DAT_00b4d4f0_0075F090->GetPixel(0, row);
		GetColorChannels_0075F090(color, red, green, blue);
	}

	uint8_t pad_0x00[0x14];
	cSTETerrain *mTerrain;               // +0x14
	uint8_t pad_0x18[0x38 - 0x18];
	int mVertexCountX;                   // +0x38
	uint8_t pad_0x3c[8];
	tSurfacePoint_0075F090 *mSurfacePoints;       // +0x44, per vertex
	float *mLavaDepths;                  // +0x48, per vertex
	SC4Rect<int32_t> mSourceRect;             // +0x4c
	SC4Rect<int32_t> mLavaRect;               // +0x5c
	uint8_t pad_0x6c[0x8c - 0x6c];
	tTerrainVertex_0075F090 *mTerrainVertices;    // +0x8c
};

#pragma code_seg(".text$0075F090")
void cSTEVolcanoLava_0075F090::PrepareForDisplay()
{
	UpdateSteamEffects_0075F090();
	if (!DAT_00b4d4f0_0075F090)
		return;
	float depthRange = DAT_00b0d770_0075F090 - DAT_00b0d76c_0075F090;
	uint8_t alphaRange = 0xff - DAT_00b0d768_0075F090;
	SC4Rect<int32_t> lavaRect;
	lavaRect.left = 0x7fffffff;
	lavaRect.top = 0x7fffffff;
	lavaRect.right = 0x80000000;
	lavaRect.bottom = 0x80000000;
	SC4Rect<int32_t> rect = mLavaRect;
	mTerrain->PadRectangle(rect, 1);
	for (int z = rect.top; z <= rect.bottom; z++)
	{
		int vertex = mVertexCountX * z + rect.left;
		for (int x = rect.left; x <= rect.right; x++, vertex++)
		{
			if (mLavaDepths[vertex] > 0.0f)
			{
				if (x < lavaRect.left)
					lavaRect.left = x;
				if (x > lavaRect.right)
					lavaRect.right = x;
				if (z < lavaRect.top)
					lavaRect.top = z;
				if (z > lavaRect.bottom)
					lavaRect.bottom = z;
			}
			mSurfacePoints[vertex].y = mTerrainVertices[vertex].height + mLavaDepths[vertex];
			if (!(mLavaDepths[vertex] <= DAT_00b0d788_0075F090) && mTerrain->IsWaterVertex(vertex))
			{
				float waterDepth = mTerrain->GetWaterLevel(vertex) - mSurfacePoints[vertex].y;
				if (waterDepth >= 0.0f && waterDepth < 2.0f)
					AddSteamEffect_0075F090(x, z);
			}
			GetLavaColor_0075F090(mLavaDepths[vertex], &mSurfacePoints[vertex].red, &mSurfacePoints[vertex].green, &mSurfacePoints[vertex].blue);
			if (mLavaDepths[vertex] <= 0.0f)
				mSurfacePoints[vertex].alpha = 0;
			else if (mLavaDepths[vertex] <= DAT_00b0d76c_0075F090)
				mSurfacePoints[vertex].alpha = DAT_00b0d768_0075F090;
			else if (mLavaDepths[vertex] >= DAT_00b0d770_0075F090)
				mSurfacePoints[vertex].alpha = 0xff;
			else
				mSurfacePoints[vertex].alpha = (uint8_t)((mLavaDepths[vertex] - DAT_00b0d76c_0075F090) / depthRange * alphaRange) + DAT_00b0d768_0075F090;
		}
	}
	mLavaRect = lavaRect;
}
#pragma code_seg()
