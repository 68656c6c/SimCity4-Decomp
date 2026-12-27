// Sets the texture matrix of a stage (on the device when it is stage 0 or multitexturing is available) and
// keeps a copy for stage 1. (The class is not known here, its code lies next to SC4DrawContext.)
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

class cGDriver
{
public:
	virtual void vfn_0x0_007D4340();
	virtual void vfn_0x4_007D4340();
	virtual void vfn_0x8_007D4340();
	virtual void vfn_0xc_007D4340();
	virtual void vfn_0x10_007D4340();
	virtual void vfn_0x14_007D4340();
	virtual void vfn_0x18_007D4340();
	virtual void vfn_0x1c_007D4340();
	virtual void vfn_0x20_007D4340();
	virtual void vfn_0x24_007D4340();
	virtual void vfn_0x28_007D4340();
	virtual void vfn_0x2c_007D4340();
	virtual void vfn_0x30_007D4340();
	virtual void vfn_0x34_007D4340();
	virtual void vfn_0x38_007D4340();
	virtual void vfn_0x3c_007D4340();
	virtual void vfn_0x40_007D4340();
	virtual void vfn_0x44_007D4340();
	virtual void vfn_0x48_007D4340();
	virtual void vfn_0x4c_007D4340();
	virtual void vfn_0x50_007D4340();
	virtual void vfn_0x54_007D4340();
	virtual void vfn_0x58_007D4340();
	virtual void vfn_0x5c_007D4340();
	virtual void vfn_0x60_007D4340();
	virtual void vfn_0x64_007D4340();
	virtual void vfn_0x68_007D4340();
	virtual void vfn_0x6c_007D4340();
	virtual void vfn_0x70_007D4340();
	virtual void vfn_0x74_007D4340();
	virtual void vfn_0x78_007D4340();
	virtual void vfn_0x7c_007D4340();
	virtual void vfn_0x80_007D4340();
	virtual void vfn_0x84_007D4340();
	virtual void vfn_0x88_007D4340();
	virtual void vfn_0x8c_007D4340();
	virtual void vfn_0x90_007D4340();
	virtual void vfn_0x94_007D4340();
	virtual void vfn_0x98_007D4340();
	virtual void vfn_0x9c_007D4340();
	virtual void vfn_0xa0_007D4340();
	virtual void vfn_0xa4_007D4340();
	virtual void vfn_0xa8_007D4340();
	virtual void vfn_0xac_007D4340();
	virtual void vfn_0xb0_007D4340();
	virtual void vfn_0xb4_007D4340();
	virtual void vfn_0xb8_007D4340();
	virtual void vfn_0xbc_007D4340();
	virtual void vfn_0xc0_007D4340();
	virtual void vfn_0xc4_007D4340();
	virtual void vfn_0xc8_007D4340();
	virtual void TexStage(int stage);                                      // +0xcc
	virtual void vfn_0xd0_007D4340();
	virtual void TexStageMatrix(const cS3DMatrix_007D4340 *matrix, int a, int b, int c);   // +0xd4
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
	void SetTextureMatrix(const cS3DMatrix_007D4340 *matrix, int stage);

	char pad_0x00[0x30];
	cGDriver *driver;       // +0x30
	int field_0x34;
	tDriverInfo_007D4340 *info;      // +0x38
	char pad_0x3c[0xe0 - 0x3c];
	tTextureStage_007D4340 *stages;  // +0xe0
};

#pragma code_seg(".text$007D4340")
void cDrawContext_007D4340::SetTextureMatrix(const cS3DMatrix_007D4340 *matrix, int stage)
{
	if (stage == 0 || info->caps->multitexture)
	{
		EnableTextureStateFlag_007D4340(0x10, stage);
		driver->TexStage(stage);
		driver->TexStageMatrix(matrix, 4, 2, 1);
	}
	stages[stage].hasMatrix = true;
	if (stage == 1)
		stages[1].matrix = *matrix;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
