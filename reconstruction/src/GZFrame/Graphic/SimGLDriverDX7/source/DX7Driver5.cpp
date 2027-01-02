#include "DX7Driver.h"

namespace nSGLDX7
{

extern const uint32_t kTestFunc[];       // 0x00AC44EC

uint32_t PackColor(float r, float g, float b, float a);                  // 0x00881AB0

// float in 0..1 to a byte: the float is biased by 49152.0 so the 8.8 fixed point value
// lands in the mantissa; bytes are then rounded down by v - (v >> 8) (about 255 * x)
inline uint8_t FloatToByte(float f)
{
	float t = f + 49152.0f;
	uint32_t v = *(uint32_t *)&t + 0xB8C00000u;
	return (uint8_t)(v - (v >> 8));
}

#pragma code_seg(".text$00881AB0")
uint32_t PackColor(float r, float g, float b, float a)
{
	uint32_t A = FloatToByte(a);
	uint32_t R = FloatToByte(r);
	uint32_t G = FloatToByte(g);
	uint32_t B = FloatToByte(b);
	return (((A << 8 | R) << 8 | G) << 8) | B;
}

#pragma code_seg(".text$00881A90")
uint32_t MapHRSlow(long hr)
{
	if (hr == (long)0x887601C2 || hr == 0)
		return 0;
	return 1;
}

#pragma code_seg(".text$00884000")
void cGDriver::LightModelAmbient(float r, float g, float b, float a)
{
	uint32_t R = FloatToByte(r);
	uint32_t G = FloatToByte(g);
	uint32_t B = FloatToByte(b);
	uint32_t color = (((-1 << 8 | R) << 8 | G) << 8) | B;
	CHECK(devState->Prepare());
	CHECK(dev->SetRenderState(0x8B, color));
}

#pragma code_seg(".text$00882F60")
void cGDriver::AlphaFunc(uint32_t gdTestFunc, float ref)
{
	devState->Prepare();
	dev->SetRenderState(0x19, kTestFunc[gdTestFunc]);
	dev->SetRenderState(0x18, FloatToByte(ref));
}

}  // namespace nSGLDX7
#pragma code_seg()
