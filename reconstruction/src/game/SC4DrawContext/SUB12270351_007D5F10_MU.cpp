#include <vector>
#include "gzcom.h"

// default fill value of an unset vector component
extern float DAT_00b4e324_007D5F10;                                                        // 0x00B4E324

struct cS3DVector3_007D5F10
{
	float x, y, z;
	cS3DVector3_007D5F10() : x(DAT_00b4e324_007D5F10), y(DAT_00b4e324_007D5F10), z(DAT_00b4e324_007D5F10) {}
	cS3DVector3_007D5F10(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float &operator[](int i) { return (&x)[i]; }
};

struct cS3DMatrix3_007D5F10
{
	cS3DVector3_007D5F10 rows[3];
	// codegen-only: __forceinline; the plain form stays a call (133 differing lines)
	__forceinline cS3DMatrix3_007D5F10() {}
	void SetColumn_007D5F10(int i, const cS3DVector3_007D5F10 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_007D5F10(0, cS3DVector3_007D5F10(1.0f, 0.0f, 0.0f));
		SetColumn_007D5F10(1, cS3DVector3_007D5F10(0.0f, 1.0f, 0.0f));
		SetColumn_007D5F10(2, cS3DVector3_007D5F10(0.0f, 0.0f, 1.0f));
	}
};

struct cS3DTransform_007D5F10
{
	uint8_t changeCount_007D5F10;
	uint8_t changeFlags_007D5F10;
	cS3DMatrix3_007D5F10 rotation;    // +0x04
	cS3DVector3_007D5F10 position;    // +0x28
	float scale;             // +0x34
	// codegen-only: __forceinline; plain inline stays a call (122 differing lines)
	__forceinline cS3DTransform_007D5F10() : changeCount_007D5F10(0), changeFlags_007D5F10(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags_007D5F10 = 0;
		changeCount_007D5F10 = 0;
	}
};

struct cColor4_007D5F10
{
	float red, green, blue, alpha;
	cColor4_007D5F10() : red(1.0f), green(1.0f), blue(1.0f), alpha(1.0f) {}
	cColor4_007D5F10(const cColor4_007D5F10 &o) : red(o.red), green(o.green), blue(o.blue), alpha(o.alpha) {}
};

struct cColorRGB_007D5F10
{
	int red, green, blue;
	cColorRGB_007D5F10(const cColorRGB_007D5F10 &o) : red(o.red), green(o.green), blue(o.blue) {}
};
extern cColorRGB_007D5F10 gDefaultFogColor_007D5F10;                                                   // 0x00B0DC44

struct cViewport_007D5F10
{
	float left, top, right, bottom;
	cViewport_007D5F10() : left(DAT_00b4e324_007D5F10), top(DAT_00b4e324_007D5F10), right(DAT_00b4e324_007D5F10), bottom(DAT_00b4e324_007D5F10) {}
	void Set(float l, float t, float r, float b) { left = l; top = t; right = r; bottom = b; }
};

namespace nSGLDX7 { void RZMemSet(void *p, uint8_t value, uint32_t count); }         // 0x0090FFB1

struct sTexCombiner_007D5F10                // 12 bytes, passed to 0x007D3030
{
	uint8_t rgbOperation, rgbFirst, rgbSecond, rgbThird;
	uint8_t alphaOperation, alphaFirst, alphaSecond, alphaThird;
	uint8_t rgbScale, alphaScale;
	uint16_t flags;
	sTexCombiner_007D5F10()
	{
		rgbOperation = 1;
		rgbFirst = 0;
		rgbSecond = 3;
		rgbThird = 1;
		alphaOperation = 1;
		alphaFirst = 0;
		alphaSecond = 3;
		alphaThird = 1;
		rgbScale = 0;
		alphaScale = 0;
		flags = 0;
	}
};
// a packed render state word and the mask of its valid bits (007D6320)
struct cSC4PackedRenderState_007D5F10
{
	uint32_t flags;
	uint32_t mask;
	cSC4PackedRenderState_007D5F10() : flags(0), mask(0) {}
};
struct sTextureStageState_007D5F10          // 0x68 bytes
{
	sTextureStageState_007D5F10();          // 0x007D3C60
	char pad_0x00[0x68];
};
// The destructor 0x007D5BB0 frees the vectors at +0x54, +0x60, +0x6c, +0xe0, +0x12c and +0x1ec.
class SC4DrawContext_007D5F10
{
public:
	SC4DrawContext_007D5F10();
	~SC4DrawContext_007D5F10();                 // 0x007D5BB0

	bool field_0x00_007D5F10;
	int field_0x04_007D5F10, field_0x08_007D5F10, field_0x0c_007D5F10, field_0x10_007D5F10, field_0x14_007D5F10, field_0x18_007D5F10, field_0x1c_007D5F10;
	int field_0x20_007D5F10, field_0x24_007D5F10, field_0x28_007D5F10, field_0x2c_007D5F10, field_0x30_007D5F10, field_0x34_007D5F10, field_0x38_007D5F10, field_0x3c_007D5F10;
	int field_0x40_007D5F10, field_0x44_007D5F10, field_0x48_007D5F10, field_0x4c_007D5F10;
	int pad_0x50;
	std::vector<cColor4_007D5F10> colors;       // +0x54
	std::vector<int> field_0x60;
	std::vector<int> field_0x6c;
	bool field_0x78_007D5F10, field_0x79_007D5F10;
	int field_0x7c_007D5F10;
	cSC4PackedRenderState_007D5F10 field_0x80;
	cSC4PackedRenderState_007D5F10 field_0x88;
	bool field_0x90_007D5F10;
	cColorRGB_007D5F10 fogColor_007D5F10;                // +0x94
	bool field_0xa0_007D5F10;
	cViewport_007D5F10 viewport;                // +0xa4
	float field_0xb4_007D5F10, field_0xb8_007D5F10;
	int field_0xbc_007D5F10;
	sTexCombiner_007D5F10 firstCombiner;        // +0xc0
	cSC4PackedRenderState_007D5F10 field_0xcc;
	sTexCombiner_007D5F10 secondCombiner;       // +0xd4
	std::vector<sTextureStageState_007D5F10> stages;   // +0xe0
	int stageStateCount_007D5F10;               // +0xec
	bool field_0xf0_007D5F10;
	int field_0xf4[14];
	std::vector<int> field_0x12c;
	bool field_0x138_007D5F10;
	cS3DTransform_007D5F10 modelTransform;      // +0x13c
	cS3DTransform_007D5F10 viewTransform;       // +0x174
	int pad_0x1ac[16];
	std::vector<int> field_0x1ec;
	bool field_0x1f8_007D5F10;
	int field_0x1fc_007D5F10;
};

#pragma code_seg(".text$007D5F10")
SC4DrawContext_007D5F10::SC4DrawContext_007D5F10()
	: field_0x00_007D5F10(false), field_0x04_007D5F10(0), field_0x08_007D5F10(0), field_0x0c_007D5F10(0), field_0x10_007D5F10(0), field_0x14_007D5F10(0), field_0x18_007D5F10(0),
	field_0x1c_007D5F10(0), field_0x20_007D5F10(0), field_0x24_007D5F10(0), field_0x28_007D5F10(0), field_0x2c_007D5F10(0), field_0x30_007D5F10(0), field_0x34_007D5F10(0),
	field_0x38_007D5F10(0), field_0x3c_007D5F10(0), field_0x40_007D5F10(0), field_0x44_007D5F10(0), field_0x48_007D5F10(0), field_0x4c_007D5F10(0),
	field_0x78_007D5F10(false), field_0x79_007D5F10(false), field_0x7c_007D5F10(1),
	field_0x90_007D5F10(false), fogColor_007D5F10(gDefaultFogColor_007D5F10), field_0xa0_007D5F10(false), field_0xb4_007D5F10(3.4028235e38f),
	field_0xb8_007D5F10(3.4028235e38f), field_0xbc_007D5F10(0), stageStateCount_007D5F10(1), field_0xf0_007D5F10(true),
	field_0x138_007D5F10(false),
	field_0x1f8_007D5F10(false), field_0x1fc_007D5F10(0)
{
	colors.resize(11, cColor4_007D5F10());
	nSGLDX7::RZMemSet(field_0xf4, 0, sizeof(field_0xf4));
	viewport.Set(3.4028235e38f, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
