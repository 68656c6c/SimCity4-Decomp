// Sets the texture matrix of a stage (on the device when it is stage 0 or multitexturing is available) and
// keeps a copy for stage 1. (The class is not known here, its code lies next to SC4DrawContext.)
#include "cIGZGDriver.h"
struct cS3DVector4_007D4340
{
	cS3DVector4_007D4340 &operator=(const cS3DVector4_007D4340 &src) { x = src.x; y = src.y; z = src.z; w = src.w; return *this; }

	float x, y, z, w;
};

struct cS3DMatrix_007D4340
{
	// codegen-only: __forceinline (the plain form is called, not expanded, here).
	__forceinline cS3DMatrix_007D4340 &operator=(const cS3DMatrix_007D4340 &src)
	{
		rows[0] = src.rows[0];
		rows[1] = src.rows[1];
		rows[2] = src.rows[2];
		rows[3] = src.rows[3];
		return *this;
	}

	cS3DVector4_007D4340 rows[4];
};

struct tDriverCaps_007D4340
{
	char pad_0x00[0x17c];
	bool multitexture;   // +0x17c
};

struct tDriverInfo_007D4340
{
	char pad_0x00[0x0c];
	tDriverCaps_007D4340 *caps;   // +0x0c
};

struct tTextureStage_007D4340   // 0x68 bytes
{
	int texture;
	int blend;
	char pad_0x08[0x24 - 0x08];
	bool hasMatrix;      // +0x24
	cS3DMatrix_007D4340 matrix;   // +0x28
};

class cDrawContext_007D4340
{
public:
	void EnableTextureStateFlag_007D4340(int flag, int stage);   // 0x007D4180
	void SetTexTransform4(const cS3DMatrix_007D4340 *matrix, int stage);

	char pad_0x00[0x30];
	cIGZGDriver *driver;       // +0x30
	int field_0x34;
	tDriverInfo_007D4340 *info;      // +0x38
	char pad_0x3c[0xe0 - 0x3c];
	tTextureStage_007D4340 *stages;  // +0xe0
};

#pragma code_seg(".text$007D4340")
void cDrawContext_007D4340::SetTexTransform4(const cS3DMatrix_007D4340 *matrix, int stage)
{
	if (stage == 0 || info->caps->multitexture)
	{
		EnableTextureStateFlag_007D4340(0x10, stage);
		driver->TexStage(stage);
		driver->TexStageMatrix(&matrix->rows[0].x, 4, 2, 1);
	}
	stages[stage].hasMatrix = true;
	if (stage == 1)
		stages[1].matrix = *matrix;
}
#pragma code_seg()
