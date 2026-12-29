// flags: game
#include "cIGZBuffer.h"
#include "cRZRect.h"
// Rounds to the nearest integer, halves to the even one.
#include <math.h>
inline int RoundToInt(float value)
{
	if (!(value >= -2147483648.0f && value < 2147483648.0f))
		return (int)0x80000000;                 // what fistp stores for a value out of range
	double whole = floor((double)value);
	double rest = value - whole;
	int result = (int)whole;
	if (rest > 0.5 || (rest == 0.5 && (result & 1)))
		result++;
	return result;
}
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

template <class T> class cRZAutoRefCount
{
public:
	void Reset()
	{
		T *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}
	void **AsPPVoid()
	{
		Reset();
		return reinterpret_cast<void **>(&object);
	}
	T *operator->() const { return object; }

private:
	T *object;
};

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
			scaleX = RoundToInt(fixedX);
			float fixedY = newScaleY * 65536.0;
			scaleY = RoundToInt(fixedY);
			float inverseX = 65536.0 / newScaleX;
			inverseScaleX = RoundToInt(inverseX);
			float inverseY = 65536.0 / newScaleY;
			inverseScaleY = RoundToInt(inverseY);
			if (scaleX == 0x10000 && scaleY == 0x10000)
			{
				offsetX = RoundToInt(x);
				offsetY = RoundToInt(y);
				scaled = false;
				target = area;
				target.Offset(offsetX, offsetY);
			}
			else
			{
				offsetX = RoundToInt(inverseScaleX * x);
				offsetY = RoundToInt(inverseScaleY * y);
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
	bltSource.Reset();
	return false;
}
#pragma code_seg()
