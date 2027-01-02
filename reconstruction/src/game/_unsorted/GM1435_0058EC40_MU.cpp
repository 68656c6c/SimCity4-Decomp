#include "cSC4EffectsManager.h"
#include "cISC4LightingManager.h"

extern cISC4LightingManager *gLightingManager_0058EC40;   // 0x00B43DDC

__forceinline cS3DVector3 operator*(float factor, const cS3DVector3 &v) { return cS3DVector3(factor * v.x, factor * v.y, factor * v.z); }
__forceinline int FloorToInt_0058EC40(float value)
{
	float biased = (value - 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == (float)(result + 1))
		result = result + 1;
	return result;
}

#pragma code_seg(".text$0058EC40")
// Gives the lighting the color and the strength that the tint has after the elapsed time.
void cSC4EffectsManager::UpdateLightingTint(float elapsed)
{
	float time = elapsed * tintRate + tintTime;
	tintTime = time;
	if (time > 1.0f)
	{
		tintRate = 0.0f;
		gLightingManager_0058EC40->ResetLightingTint();
		return;
	}
	const cS3DVector3 *colors = tint.colors.begin();
	cS3DVector3 color;
	int last = (int)(tint.colors.end() - colors) - 1;
	if (last == 0)
	{
		color = colors[0];
	}
	else
	{
		float position = (float)(unsigned)last * time;
		int index = FloorToInt_0058EC40(position);
		float fraction = position - (float)(unsigned)index;
		if (fraction > 0.0f)
		{
			const cS3DVector3 *value = &colors[index];
			cS3DVector3 b = fraction * value[1];
			cS3DVector3 a = (1.0f - fraction) * value[0];
			color.x = b.x + a.x; color.y = b.y + a.y; color.z = b.z + a.z;
		}
		else
		{
			color = colors[index];
		}
	}
	const float *strengths = tint.strengths.begin();
	float strength;
	unsigned int lastStrength = (int)(tint.strengths.end() - strengths) - 1;
	if (lastStrength == 0)
	{
		strength = strengths[0];
	}
	else
	{
		float position = (float)(unsigned)lastStrength * time;
		int index = FloorToInt_0058EC40(position);
		float fraction = position - (float)(unsigned)index;
		if (fraction > 0.0f)
		{
			strength = (strengths[index + 1] - strengths[index]) * fraction + strengths[index];
		}
		else
		{
			strength = strengths[index];
		}
	}
	gLightingManager_0058EC40->SetLightingTint(color, strength);
}
#pragma code_seg()
