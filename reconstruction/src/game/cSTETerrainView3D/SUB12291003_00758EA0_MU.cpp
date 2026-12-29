#include <stddef.h>
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
void *operator new[](size_t size);                    // 0x5E55E0
struct tEdgeVertex_00758EA0 { float x, y, z; uint8_t b, g, r, a; float u, v; };                 // 24 bytes
struct tColorVertex_00758EA0 { float x, y, z; uint8_t b, g, r, a; };                            // 16 bytes
struct tSurfaceVertex_00758EA0 { float field_0x00[8]; };                                        // 32 bytes
// type and global names below are guesses from use; offsets and addresses are from the listing
struct cISC4LightingManager_00758EA0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual uint32_t GetColor(int, int);              // +0x54
};
extern cISC4LightingManager_00758EA0 *gLightingManager_00758EA0;        // 0xB4C7A0
extern uint32_t gCellsPerStrip_00758EA0;                       // 0xB4C744
extern int gStripCount_00758EA0;                               // 0xB4C748
extern int gVerticesX_00758EA0;                                // 0xB4C74C
extern int gVerticesZ_00758EA0;                                // 0xB4C750
extern int gVertexCount_00758EA0;                              // 0xB4C754
extern tSurfaceVertex_00758EA0 *gSurfaceVertices_00758EA0;              // 0xB4C758
extern tSurfaceVertex_00758EA0 *gSurfaceVertices2_00758EA0;             // 0xB4C75C
extern uint32_t gIndicesPerStrip_00758EA0;                     // 0xB4C700
extern short *gStripIndices_00758EA0;                          // 0xB4C6FC
extern short *gStripIndicesFlipped_00758EA0;                   // 0xB4C6F8
extern short *gQuadIndices_00758EA0;                           // 0xB4C6B4
extern short *gAllIndices_00758EA0;                            // 0xB4C6F4
extern short *gIndexScratch_00758EA0;                          // 0xB4C6B8
extern std::vector<int> *gStripLists_00758EA0;                 // 0xB4C6B0
extern std::vector<int> *gStripLists2_00758EA0;                // 0xB4C6AC
extern short gQuadPattern_00758EA0[6];                         // 0xB4C6E8
extern short gQuadPatternFlipped_00758EA0[6];                  // 0xB4C6DC
extern tEdgeVertex_00758EA0 *gEdgeVertices_00758EA0[4][3];              // 0xB4C760, per map edge and layer
extern tColorVertex_00758EA0 *gEdgeColorVertices_00758EA0[4];           // 0xB4C790
extern float gLayerTextureScale_00758EA0[3];                   // 0xB4BE00
extern float gMapSizeZ_00758EA0;                               // 0xB4C730
extern float gMapSizeX_00758EA0;                               // 0xB4C734
extern const float kEdgeStartX_00758EA0[4];                    // 0xAB4344
extern const float kEdgeStartZ_00758EA0[4];                    // 0xAB4354
extern float gEdgeStepX_00758EA0[4];                           // 0xB0D738
extern float gEdgeStepZ_00758EA0[4];                           // 0xB0D748
extern int *gRowInts0_00758EA0, *gRowInts1_00758EA0, *gRowInts2_00758EA0, *gRowInts3_00758EA0;          // 0xB4C6D8, D4, C8, C4
extern uint8_t *gRowBytes0_00758EA0, *gRowBytes1_00758EA0, *gRowBytes2_00758EA0, *gRowBytes3_00758EA0;  // 0xB4C6D0, CC, C0, BC
extern int g_b0d700_00758EA0, g_b0d704_00758EA0;
void FUN_00752430_00758EA0();
void FUN_00752520_00758EA0();
#pragma code_seg(".text$00758EA0")
void AllocateTerrainBuffers_00758EA0()
{
	if (!gSurfaceVertices_00758EA0)
		gSurfaceVertices_00758EA0 = new tSurfaceVertex_00758EA0[gVertexCount_00758EA0];
	FUN_00752430_00758EA0();
	if (!gSurfaceVertices2_00758EA0)
		gSurfaceVertices2_00758EA0 = new tSurfaceVertex_00758EA0[gVertexCount_00758EA0];
	FUN_00752520_00758EA0();
	gIndicesPerStrip_00758EA0 = gCellsPerStrip_00758EA0 * 6;
	if (!gStripIndices_00758EA0)
		gStripIndices_00758EA0 = new short[gIndicesPerStrip_00758EA0];
	if (!gStripIndicesFlipped_00758EA0)
		gStripIndicesFlipped_00758EA0 = new short[gIndicesPerStrip_00758EA0];
	if (!gQuadIndices_00758EA0)
		gQuadIndices_00758EA0 = new short[gIndicesPerStrip_00758EA0];
	int index = 0;
	for (uint32_t cell = 0; cell < gCellsPerStrip_00758EA0; cell++)
	{
		int corner = cell * 4;
		gStripIndices_00758EA0[index++] = cell;
		gStripIndices_00758EA0[index++] = cell + gVerticesX_00758EA0;
		gStripIndices_00758EA0[index++] = gVerticesX_00758EA0 + cell + 1;
		gStripIndices_00758EA0[index++] = cell;
		gStripIndices_00758EA0[index++] = gVerticesX_00758EA0 + cell + 1;
		gStripIndices_00758EA0[index] = cell + 1;
		index -= 5;
		gStripIndicesFlipped_00758EA0[index++] = cell;
		gStripIndicesFlipped_00758EA0[index++] = cell + gVerticesX_00758EA0;
		gStripIndicesFlipped_00758EA0[index++] = cell + 1;
		gStripIndicesFlipped_00758EA0[index++] = cell + 1;
		gStripIndicesFlipped_00758EA0[index++] = cell + gVerticesX_00758EA0;
		gStripIndicesFlipped_00758EA0[index] = gVerticesX_00758EA0 + cell + 1;
		index -= 5;
		gQuadIndices_00758EA0[index++] = corner;
		gQuadIndices_00758EA0[index++] = corner + 1;
		gQuadIndices_00758EA0[index++] = corner + 2;
		gQuadIndices_00758EA0[index++] = corner + 2;
		gQuadIndices_00758EA0[index++] = corner + 3;
		gQuadIndices_00758EA0[index++] = corner;
	}
	gAllIndices_00758EA0 = new short[gStripCount_00758EA0 * gIndicesPerStrip_00758EA0];
	int scratchSize = gStripCount_00758EA0 * (gCellsPerStrip_00758EA0 + 1);
	gIndexScratch_00758EA0 = new short[scratchSize];
	gStripLists_00758EA0 = new std::vector<int>[gStripCount_00758EA0];
	gStripLists2_00758EA0 = new std::vector<int>[gStripCount_00758EA0];
	gQuadPattern_00758EA0[0] = 0;
	gQuadPattern_00758EA0[1] = 2;
	gQuadPattern_00758EA0[2] = 3;
	gQuadPattern_00758EA0[3] = 0;
	gQuadPattern_00758EA0[4] = 3;
	gQuadPattern_00758EA0[5] = 1;
	gQuadPatternFlipped_00758EA0[0] = 0;
	gQuadPatternFlipped_00758EA0[1] = 2;
	gQuadPatternFlipped_00758EA0[2] = 1;
	gQuadPatternFlipped_00758EA0[3] = 1;
	gQuadPatternFlipped_00758EA0[4] = 2;
	gQuadPatternFlipped_00758EA0[5] = 3;
	int edge;
	for (edge = 0; edge < 4; edge++)
	{
		int count = (edge & 1) ? gVerticesZ_00758EA0 : gVerticesX_00758EA0;
		for (int layer = 0; layer < 3; layer++)
			gEdgeVertices_00758EA0[edge][layer] = new tEdgeVertex_00758EA0[count * 2];
		gEdgeColorVertices_00758EA0[edge] = new tColorVertex_00758EA0[count * 2];
	}
	uint32_t color = gLightingManager_00758EA0->GetColor(0, 0);
	uint8_t red = (color >> 16) & 0xff;
	uint8_t green = (color >> 8) & 0xff;
	uint8_t blue = color & 0xff;
	for (edge = 0; edge < 4; edge++)
	{
		float x = gMapSizeX_00758EA0 * kEdgeStartX_00758EA0[edge];
		float z = gMapSizeZ_00758EA0 * kEdgeStartZ_00758EA0[edge];
		int count = (edge & 1) ? gVerticesZ_00758EA0 : gVerticesX_00758EA0;
		for (int i = 0; i < count; i++)
		{
			float along = (edge & 1) ? z : x;
			for (int layer = 0; layer < 3; layer++)
			{
				gEdgeVertices_00758EA0[edge][layer][i + count].x = x;
				gEdgeVertices_00758EA0[edge][layer][i].x = x;
				gEdgeVertices_00758EA0[edge][layer][i + count].u = gLayerTextureScale_00758EA0[layer] * along;
				gEdgeVertices_00758EA0[edge][layer][i].u = gEdgeVertices_00758EA0[edge][layer][i + count].u;
				gEdgeVertices_00758EA0[edge][layer][i + count].z = z;
				gEdgeVertices_00758EA0[edge][layer][i].z = z;
				gEdgeVertices_00758EA0[edge][layer][i + count].a = 255;
				gEdgeVertices_00758EA0[edge][layer][i].a = 255;
				if (layer == 2)
					gEdgeVertices_00758EA0[edge][layer][i + count].v = 0.0f;
				else
				{
					gEdgeVertices_00758EA0[edge][layer][i].v = 0.0f;
					gEdgeVertices_00758EA0[edge][layer][i + count].v = 1.0f;
				}
			}
			gEdgeVertices_00758EA0[edge][2][i + count].y = 0.0f;
			gEdgeVertices_00758EA0[edge][2][i + count].v = 0.0f;
			gEdgeColorVertices_00758EA0[edge][i + count].x = x;
			gEdgeColorVertices_00758EA0[edge][i].x = x;
			gEdgeColorVertices_00758EA0[edge][i + count].z = z;
			gEdgeColorVertices_00758EA0[edge][i].z = z;
			gEdgeColorVertices_00758EA0[edge][i].r = red;
			gEdgeColorVertices_00758EA0[edge][i].g = green;
			gEdgeColorVertices_00758EA0[edge][i].b = blue;
			gEdgeColorVertices_00758EA0[edge][i + count].a = 255;
			gEdgeColorVertices_00758EA0[edge][i].a = 255;
			x += gEdgeStepX_00758EA0[edge];
			z += gEdgeStepZ_00758EA0[edge];
		}
	}
	gRowInts0_00758EA0 = new int[gVerticesZ_00758EA0];
	gRowInts1_00758EA0 = new int[gVerticesZ_00758EA0];
	gRowBytes0_00758EA0 = new uint8_t[gVerticesZ_00758EA0];
	gRowBytes1_00758EA0 = new uint8_t[gVerticesZ_00758EA0];
	gRowInts2_00758EA0 = new int[gVerticesZ_00758EA0];
	gRowInts3_00758EA0 = new int[gVerticesZ_00758EA0];
	gRowBytes2_00758EA0 = new uint8_t[gVerticesZ_00758EA0];
	gRowBytes3_00758EA0 = new uint8_t[gVerticesZ_00758EA0];
	g_b0d700_00758EA0 = 5;
	g_b0d704_00758EA0 = 4;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
