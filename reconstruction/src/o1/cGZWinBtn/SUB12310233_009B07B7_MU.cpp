// flags: o1
// flags: o1
// cGZWinBtn::GetMinMaxInfo: the smallest and largest size of a button in its style, for its image and its caption with the gutters.
// Class as in GZWinBtn.cpp (name from the Mac build symbols): cIGZWinBtn at +0, cGZWin at +4.
#include <algorithm>
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"

class cGZWinBtn : public cIGZWinBtn, public cGZWin
{
public:
	virtual bool GetMinMaxInfo(cRZRect &info) const;

protected:
	int32_t PaddedTextWidth() const { return textW + gutterL + gutterR; }
	int32_t PaddedTextHeight() const { return textH + gutterT + gutterB; }

	uint32_t btnFlags;                            // +0xDC
	uint8_t pad_0xe0[0x14];
	int16_t textX, textY;                         // +0xF4
	int16_t textW, textH;                         // +0xF8
	int32_t captionStyle;                         // +0xFC
	int16_t captionAlign;                         // +0x100
	uint8_t gutterL, gutterT, gutterR, gutterB;   // +0x102
	cRZAutoRefCount<cIGZFont> font;               // +0x108
	uint32_t fontStyle;                           // +0x10C
	uint32_t fontColors[6];                       // +0x110 (0x8000000: unset)
	uint32_t soundIDs[3];                         // +0x128
	int32_t style;                                // +0x134
	int32_t state;                                // +0x138
	cRZRect imageRect;                            // +0x13C
	int32_t drawX, drawY, drawZ;                  // +0x14C
	cRZAutoRefCount<cIGZBuffer> image;            // +0x158
};

#pragma code_seg(".text$009B07B7")
bool cGZWinBtn::GetMinMaxInfo(cRZRect &info) const
{
	int32_t imageW = imageRect.Width();
	int32_t imageH = imageRect.Height();
	int32_t padW = PaddedTextWidth();
	int32_t padH = PaddedTextHeight();
	switch (style)
	{
	case 1:
		info.left = padW;
		info.top = padH;
		info.right = 0x7FFFFFFF;
		info.bottom = 0x7FFFFFFF;
		break;
	case 2:
	case 3:
		if (btnFlags & 4)
		{
			if (btnFlags & 0x40)
				info.left = rect24.Width();
			else
			{
				info.left = padW;
				if (padW < imageW)
					info.left = imageW;
			}
			info.top = padH;
			if (padH < imageH)
				info.top = imageH;
		}
		else
		{
			info.left = imageW;
			info.top = imageH;
		}
		info.bottom = 0x7FFFFFFF;
		info.right = 0x7FFFFFFF;
		break;
	case 4:
		if (btnFlags & 4)
		{
			int32_t height = imageRect.Height();
			int32_t minHeight = PaddedTextHeight();
			info.left = imageRect.Width() + PaddedTextWidth();
			info.top = std::max(height, minHeight);
			info.right = 0x7FFFFFFF;
			if (info.top > 0)
				info.bottom = info.top;
			else
				info.bottom = 0x7FFFFFFF;
		}
		else
		{
			info.left = imageRect.Width();
			info.top = imageRect.Height();
			if (info.left > 0)
				info.right = info.left;
			else
				info.right = 0x7FFFFFFF;
			if (info.top > 0)
				info.bottom = info.top;
			else
				info.bottom = 0x7FFFFFFF;
		}
		break;
	default:
		if (image)
		{
			info.left = imageRect.Width();
			info.top = imageRect.Height();
			if (btnFlags & 4)
			{
				if (info.left < textW)
					info.left = textW;
				if (info.top < textH)
					info.top = textH;
			}
		}
		else if (btnFlags & 4)
		{
			info.left = textW;
			info.top = textH;
		}
		else
		{
			info.left = rect24.Width();
			info.top = rect24.Height();
		}
		if (info.left > 0)
			info.right = info.left;
		else
			info.right = 0x7FFFFFFF;
		if (info.top > 0)
			info.bottom = info.top;
		else
			info.bottom = 0x7FFFFFFF;
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
