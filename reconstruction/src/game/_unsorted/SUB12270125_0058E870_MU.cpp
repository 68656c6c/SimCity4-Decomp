// Draws the flash over the whole picture, with the color and the strength that it has after the elapsed time.
#include "cSC4EffectsManager.h"
#include "cISC43DRender.h"
#include "cRZRect.h"
#include "SC4ViewUtilities.h"

inline cS3DVector3 operator*(float factor, const cS3DVector3 &v) { return cS3DVector3(factor * v.x, factor * v.y, factor * v.z); }

struct cS3DVector4_0058E870
{
	float x, y, z, w;
	cS3DVector4_0058E870() {}
	cS3DVector4_0058E870(const cS3DVector3 &v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}
};

inline int FloorToInt_0058E870(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int result = *(int *)&biased - 0x4b400000;
	if ((float)(result + 1) == value) result = result + 1;
	return result;
}
// codegen-only: __forceinline, expanded in the original; with a plain inline it stays a call (0.348)
__forceinline cS3DVector3 Interpolate_0058E870(const cS3DVector3 &a, const cS3DVector3 &b, float t) { return (1.0f - t) * a + t * b; }
inline float Interpolate_0058E870(const float &a, const float &b, float t) { return (b - a) * t + a; }

// value of an evenly spaced curve at a time between 0 and 1
// codegen-only: __forceinline, expanded twice in the original; with a plain inline it stays a call (0.524)
template <class T> __forceinline T EvaluateCurve_0058E870(const std::vector<T> &values, float time)
{
	unsigned int last = values.size() - 1;
	if (last == 0)
		return values[0];
	float position = last * time;
	unsigned int index = FloorToInt_0058E870(position);
	float fraction = position - index;
	if (fraction > 0.0f)
		return Interpolate_0058E870(values[index], values[index + 1], fraction);
	return values[index];
}

extern const cS3DVector3 gWhite_0058E870_0058E870;                       // 0x00B0A270 (1, 1, 1)

#pragma code_seg(".text$0058E870")
void cSC4EffectsManager::DrawScreenFlashes(SC4DrawContext *context, float elapsed)
{
	float time = elapsed * flashRate + flashTime;
	flashTime = time;
	if (time > 1.0f)
	{
		flashRate = 0.0f;
		return;
	}
	cS3DVector3 color = EvaluateCurve_0058E870(flash.colors, time);
	float alpha = EvaluateCurve_0058E870(flash.strengths, time);
	if (flashHasPosition)
	{
		cS3DVector3 center = context->viewUtilities->terrainCentre;
		cS3DVector2 offset(flashPosition.x - center.x, flashPosition.y - center.z);
		float radius = context->viewUtilities->pixelSize * flashRadius;
		float falloff = 1.0f - offset.LengthSquared() / (radius * radius);
		if (falloff < 0.0f)
			return;
		for (int level = 4; level > zoom; --level)
			falloff *= 0.6f;
		alpha *= falloff;
	}
	// +0x34 of the draw context. The two calls fit the slots 11 and 49 of cISC43DRender.
	cISC43DRender *target = *reinterpret_cast<cISC43DRender **>(context->pad_0x34);
	uint32_t width, height;
	target->GetViewportSize(width, height);
	cRZRect rect(0, 0, width, height);
	cS3DVector4_0058E870 fill;
	if (alpha >= 0.0f)
	{
		fill.x = color.x; fill.y = color.y; fill.z = color.z;
		fill.w = std::min(1.0f, alpha);
		context->SetRenderState(flashMaterial);
	}
	else
	{
		cS3DVector3 difference = (color - gWhite_0058E870_0058E870) * alpha;
		fill.x = difference.x; fill.y = difference.y; fill.z = difference.z;
		fill.w = -alpha;
		context->SetRenderState(darkFlashMaterial);
	}
	target->DrawViewportRectangle(rect, &fill.x, false, true);
}
#pragma code_seg()
