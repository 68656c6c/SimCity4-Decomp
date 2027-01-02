// cGZDrawContextRenderToHardware (class name from the neighbour 00A660F0): stores a colour gradient as fixed point.
#include "sc4_asm.h"

struct cRTHGradient
{
	float value[4];      // per colour channel, 0 to 1
	float perX[4];
	float perY[4];
};
class cGZDrawContextRenderToHardware
{
public:
	void SetGradient(const cRTHGradient *gradient, float x, float y);

	char pad_0x00[0x54];
	int gradientValue[4];   // +0x54, 8.24 fixed point
	int gradientPerX[4];    // +0x64, 16.16 fixed point
	int gradientPerY[4];    // +0x74
	bool gradientSet;       // +0x84
};
#pragma code_seg(".text$00A641B0")
void cGZDrawContextRenderToHardware::SetGradient(const cRTHGradient *gradient, float x, float y)
{
	if (!gradient)
	{
		gradientSet = false;
		return;
	}
	for (int i = 0; i < 4; ++i)
	{
		gradientPerX[i] = RoundToIntResult(gradient->perX[i] * 16711680.0);
		gradientPerY[i] = RoundToIntResult(gradient->perY[i] * 16711680.0);
		gradientValue[i] = (RoundToIntResult(gradient->value[i] * 16711680.0 - (gradientPerX[i] * x + gradientPerY[i] * y)) + 0x8000) << 8;
	}
	gradientSet = true;
}
#pragma code_seg()
