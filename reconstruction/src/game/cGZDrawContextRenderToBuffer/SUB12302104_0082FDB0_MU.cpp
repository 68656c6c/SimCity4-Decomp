#include "sc4_asm.h"

class cGZDrawContextRenderToBuffer
{
public:
	void SetGradientTransform(const float (*matrix)[4], float x, float y);

private:
	char pad_0x00[0x44];
	// the colour of a pixel is gradient + x * gradientPerX + y * gradientPerY; one int for each channel, 16.16 fixed point
	int gradient[4];                         // 0x44: at x = 0, y = 0
	int gradientPerX[4];                     // 0x54
	int gradientPerY[4];                     // 0x64
	bool hasGradient;                        // 0x74
};

#pragma code_seg(".text$0082FDB0")
// Fills what is drawn next with a gradient. The rows of matrix are the colour at x, y (each channel from 0 to 1) and its steps for each
// pixel and each line; they are kept as 0 to 255 in fixed point. Without a matrix the gradient is switched off.
void cGZDrawContextRenderToBuffer::SetGradientTransform(const float (*matrix)[4], float x, float y)
{
	if (matrix)
	{
		for (int i = 0; i < 4; i++)
		{
			float perX = matrix[1][i] * (255 * 65536.0);
			gradientPerX[i] = RoundToIntResult(perX);
			float perY = matrix[2][i] * (255 * 65536.0);
			gradientPerY[i] = RoundToIntResult(perY);
			float start = matrix[0][i] * (255 * 65536.0);
			int rounded = RoundToIntResult(start) + 0x8000;
			gradient[i] = static_cast<int>(rounded - (gradientPerX[i] * x + gradientPerY[i] * y));
		}
		hasGradient = true;
	}
	else
		hasGradient = false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
