#include "cIGZBuffer.h"
#include "cRZRect.h"
#include "cRZAutoRefCount.h"
#include "sc4_asm.h"

extern const float g_mantissaBias_00AC17A0[3];   // 1.5 * 2^23, 1.5 * 2^15, 1.5 * 2^7
// Smallest integer that is not below value: rounds value + 0.5 through the mantissa of a large float and corrects whole numbers.
__forceinline int CeilToInt(float value)
{
	float shifted = value + 0.5f;
	shifted += g_mantissaBias_00AC17A0[0];
	int result = *reinterpret_cast<int *>(&shifted) - 0x4b400000;
	int previous = result - 1;
	if (value == static_cast<float>(previous))
		result = previous;
	return result;
}

class cGZDrawContextRenderToBuffer
{
public:
	bool SetBltSource(cIGZUnknown *source, float x, float y, float scaleX, float scaleY, cRZRect &target);

private:
	char pad_0x00[0x24];
	cRZAutoRefCount<cIGZBuffer> bltSource;   // 0x24
	int offsetX, offsetY;                    // 0x28: in source pixels
	int scaleX, scaleY;                      // 0x30: 16.16 fixed point
	int inverseScaleX, inverseScaleY;        // 0x38: 16.16 fixed point
	bool scaled;                             // 0x40
	char pad_0x41[0xa8 - 0x41];
	int targetWidth, targetHeight;           // 0xa8
};

#pragma code_seg(".text$0082FFD0")
// Takes a buffer as the source of the next copies, drawn at x, y with a scale; target receives the area it covers. Without a buffer
// the source is let go and the result is false.
bool cGZDrawContextRenderToBuffer::SetBltSource(cIGZUnknown *source, float x, float y, float newScaleX, float newScaleY, cRZRect &target)
{
	if (source)
	{
		if (source->QueryInterface(0x20732180, bltSource.AsPPVoid()))
		{
			cRZRect area;
			bltSource->GetBufferArea(area);
			float fixedX = newScaleX * 65536.0;
			scaleX = RoundToIntResult(fixedX);
			float fixedY = newScaleY * 65536.0;
			scaleY = RoundToIntResult(fixedY);
			float inverseX = 65536.0 / newScaleX;
			inverseScaleX = RoundToIntResult(inverseX);
			float inverseY = 65536.0 / newScaleY;
			inverseScaleY = RoundToIntResult(inverseY);
			if (scaleX == 0x10000 && scaleY == 0x10000)
			{
				offsetX = RoundToIntResult(x);
				offsetY = RoundToIntResult(y);
				scaled = false;
				target = area;
				target.Offset(offsetX, offsetY);
			}
			else
			{
				offsetX = RoundToIntResult(inverseScaleX * x);
				offsetY = RoundToIntResult(inverseScaleY * y);
				scaled = true;
				target.left = CeilToInt(x - 0.5);
				target.top = CeilToInt(y - 0.5);
				target.right = CeilToInt(area.Width() * newScaleX + x - 0.5);
				target.bottom = CeilToInt(area.Height() * newScaleY + y - 0.5);
			}
			targetWidth = target.Width();
			targetHeight = target.Height();
		}
		return true;
	}
	bltSource = 0;
	return false;
}
#pragma code_seg()
