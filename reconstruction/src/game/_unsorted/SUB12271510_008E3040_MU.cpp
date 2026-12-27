// flags: o2
#include <string.h>
// Software rasterizer: viewport setup (names inferred).

// The parameter block is filled with memcpy: the binary keeps the constant scale in a stack slot and reads it and
// every global back from memory for the copy, which cl does not do for float assignments.

struct sViewParams_008E3040
{
	float scale;
	float min[2];
	float max[2];
	float nearZ;
	float farZ;
};

struct sRastSlot_008E3040
{
	unsigned int used;
	unsigned int pad_0x04[7];
};

extern float gViewMin_008E3040[2];          // 0x00B603C4
extern float gVNearRcp_008E3040;           // 0x00B603CC
extern float gVDepthK_008E3040;            // 0x00B603D0
extern float gVX1_008E3040;                // 0x00B5CAD8
extern float gVY1_008E3040;                // 0x00B5CADC
extern sViewParams_008E3040 gViewParams_008E3040;   // 0x00B5CAE0
extern float gVNear_008E3040;            // 0x00B5CAFC
extern float gVFar_008E3040;             // 0x00B5CB00
extern float gViewMax_008E3040[2];          // 0x00B16128
extern sRastSlot_008E3040 gSlots_008E3040[100];     // 0x00B5EAC4

#pragma code_seg(".text$008E3040")
void __cdecl SetViewport(float x, float y, float w, float h, float n, float f)
{
	float scale = 1.0f;
	gViewMin_008E3040[0] = x;
	gViewMin_008E3040[1] = y;
	gVX1_008E3040 = x + w;
	gVY1_008E3040 = y + h;
	gVFar_008E3040 = f;
	gVNear_008E3040 = n;
	gViewMax_008E3040[0] = x + w;
	gViewMax_008E3040[1] = y + h;
	memcpy(gViewParams_008E3040.max, gViewMax_008E3040, sizeof(gViewMax_008E3040));
	memcpy(gViewParams_008E3040.min, gViewMin_008E3040, sizeof(gViewMin_008E3040));
	memcpy(&gViewParams_008E3040.scale, &scale, sizeof(scale));
	memcpy(&gViewParams_008E3040.farZ, &gVFar_008E3040, sizeof(gVFar_008E3040));
	memcpy(&gViewParams_008E3040.nearZ, &gVNear_008E3040, sizeof(gVNear_008E3040));
	gVNearRcp_008E3040 = 1.0f / n;
	gVDepthK_008E3040 = 1.0f / (1.0f / f - gVNearRcp_008E3040);
	for (int i = 0; i < 100; i++)
		gSlots_008E3040[i].used = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
