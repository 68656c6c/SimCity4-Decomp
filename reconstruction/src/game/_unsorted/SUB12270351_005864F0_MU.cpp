// flags:
// cSC4EffectMaps_005864F0 (vtable 0x00A9F008, slot 10): raises a cell rectangle of one map to a value that falls off over a growing border
#include "gzcom.h"
#include "SC4Rect.h"
#include <vector>
#include <algorithm>
class cSC4EffectMaps_005864F0
{
public:
	void SetValueAboveTerrain(unsigned int map, const SC4Rect<int32_t> &rect, float strength, unsigned int border);
	int pad_0x00[5];
	std::vector<std::vector<float> > mMaps;                    // +0x14
	int pad_0x20[2];
	int mWidth;                                                // +0x28
	int pad_0x2c[3];
	SC4Rect<int32_t> mBounds;                                           // +0x38
	bool mDirty;                                               // +0x48
};
// codegen-only: body from the integrated source (GM168_0048ED90_M.cpp); visible, so that the fields of the rectangle stay known.
// It has to be an inline function: with the plain definition cl keeps the float parameters on the x87 stack over the call.
inline bool SC4Rect<int32_t>::Intersect(const SC4Rect<int32_t> &a, const SC4Rect<int32_t> &b)
{
	if (a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom)
	{
		bottom = 0;
		top = 0;
		right = 0;
		left = 0;
		return false;
	}
	left = a.left > b.left ? a.left : b.left;
	top = a.top > b.top ? a.top : b.top;
	right = a.right < b.right ? a.right : b.right;
	bottom = a.bottom < b.bottom ? a.bottom : b.bottom;
	return true;
}
// Inferred helper: the binary compares against a copy of the strength (a by-value parameter), made after the address of
// the cell is known, so the cell is the last parameter.
inline void RaiseCell_005864F0(float value, float &cell)
{
	cell = std::max(cell, value);
}

#pragma code_seg(".text$005864F0")
void cSC4EffectMaps_005864F0::SetValueAboveTerrain(unsigned int map, const SC4Rect<int32_t> &rect, float strength, unsigned int border)
{
	SC4Rect<int32_t> area = rect;
	map--;
	if (map < mMaps.size())
	{
		float falloff = 1.0f - 1.0f / (border + 1.0f);
		for (unsigned int i = 0; i <= border; ++i)
		{
			if (area.Intersect(area, mBounds))
			{
				for (int y = area.top; y <= area.bottom; ++y)
					for (int x = area.left; x <= area.right; ++x)
						RaiseCell_005864F0(strength, mMaps[map][y * mWidth + x]);
			}
			area.left--;
			area.top--;
			area.right++;
			area.bottom++;
			strength *= falloff;
		}
		mDirty = true;
	}
}
#pragma code_seg()
