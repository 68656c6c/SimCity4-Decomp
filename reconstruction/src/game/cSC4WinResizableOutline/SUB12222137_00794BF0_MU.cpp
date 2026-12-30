// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZRect.h"
#include "cRZString.h"

class cIGZBuffer
{
public:
	virtual void vfn_0x00_00794BF0(); virtual void vfn_0x04_00794BF0(); virtual void vfn_0x08_00794BF0(); virtual void vfn_0x0C_00794BF0();
	virtual void vfn_0x10_00794BF0(); virtual void vfn_0x14_00794BF0();
	virtual bool Lock(uint32_t flags);   // +0x18
	virtual void Unlock(uint32_t flags);   // +0x1C
	virtual void vfn_0x20_00794BF0(); virtual void vfn_0x24_00794BF0(); virtual void vfn_0x28_00794BF0(); virtual void vfn_0x2C_00794BF0();
	virtual void vfn_0x30_00794BF0(); virtual void vfn_0x34_00794BF0(); virtual void vfn_0x38_00794BF0(); virtual void vfn_0x3C_00794BF0();
	virtual void vfn_0x40_00794BF0(); virtual void vfn_0x44_00794BF0(); virtual void vfn_0x48_00794BF0(); virtual void vfn_0x4C_00794BF0();
	virtual void vfn_0x50_00794BF0(); virtual void vfn_0x54_00794BF0(); virtual void vfn_0x58_00794BF0(); virtual void vfn_0x5C_00794BF0();
	virtual void vfn_0x60_00794BF0(); virtual void vfn_0x64_00794BF0(); virtual void vfn_0x68_00794BF0(); virtual void vfn_0x6C_00794BF0();
	virtual void DrawLine(int x1, int y1, int x2, int y2, uint32_t color, int width);   // +0x70
};

class cIGZFont_00794BF0
{
public:
	virtual void vfn_0x00_00794BF0(); virtual void vfn_0x04_00794BF0(); virtual void vfn_0x08_00794BF0(); virtual void vfn_0x0C_00794BF0();
	virtual void vfn_0x10_00794BF0(); virtual void vfn_0x14_00794BF0(); virtual void vfn_0x18_00794BF0(); virtual void vfn_0x1C_00794BF0();
	virtual void vfn_0x20_00794BF0(); virtual void vfn_0x24_00794BF0(); virtual void vfn_0x28_00794BF0(); virtual void vfn_0x2C_00794BF0();
	virtual void vfn_0x30_00794BF0(); virtual void vfn_0x34_00794BF0(); virtual void vfn_0x38_00794BF0();
	virtual int GetDrawMode();   // +0x3C
	virtual void SetDrawMode(int mode);   // +0x40
	virtual void vfn_0x44_00794BF0(); virtual void vfn_0x48_00794BF0(); virtual void vfn_0x4C_00794BF0(); virtual void vfn_0x50_00794BF0();
	virtual void vfn_0x54_00794BF0(); virtual void vfn_0x58_00794BF0(); virtual void vfn_0x5C_00794BF0(); virtual void vfn_0x60_00794BF0();
	virtual void vfn_0x64_00794BF0(); virtual void vfn_0x68_00794BF0(); virtual void vfn_0x6C_00794BF0(); virtual void vfn_0x70_00794BF0();
	virtual void vfn_0x74_00794BF0(); virtual void vfn_0x78_00794BF0(); virtual void vfn_0x7C_00794BF0(); virtual void vfn_0x80_00794BF0();
	virtual void vfn_0x84_00794BF0(); virtual void vfn_0x88_00794BF0(); virtual void vfn_0x8C_00794BF0(); virtual void vfn_0x90_00794BF0();
	virtual void vfn_0x94_00794BF0(); virtual void vfn_0x98_00794BF0(); virtual void vfn_0x9C_00794BF0(); virtual void vfn_0xA0_00794BF0();
	virtual void vfn_0xA4_00794BF0(); virtual void vfn_0xA8_00794BF0(); virtual void vfn_0xAC_00794BF0(); virtual void vfn_0xB0_00794BF0();
	virtual void vfn_0xB4_00794BF0(); virtual void vfn_0xB8_00794BF0(); virtual void vfn_0xBC_00794BF0(); virtual void vfn_0xC0_00794BF0();
	virtual void vfn_0xC4_00794BF0(); virtual void vfn_0xC8_00794BF0();
	virtual void DrawText(cIGZBuffer *buffer, int x, int y, const char *text, uint32_t length, uint32_t color, uint32_t background, int flags, int clip);   // +0xCC
};

class cSC4WinResizableOutline_00794BF0
{
public:
	bool GZPaint();

	uint8_t pad_0x00[0x24];
	cRZRect mArea;            // +0x24
	uint8_t pad_0x34[0x34];
	cIGZBuffer *mBuffer;      // +0x68
	uint8_t pad_0x6C[0x6C];
	bool mIsHighlighted;      // +0xD8
	bool mIsActive;           // +0xD9
	bool mIsDragging;         // +0xDA
	uint8_t pad_0xDB[5];
	uint32_t mActiveColor;    // +0xE0
	uint32_t mDragColor;      // +0xE4
	uint32_t mNormalColor;    // +0xE8
	uint8_t pad_0xEC[0xC];
	cIGZFont_00794BF0 *mFont;          // +0xF8
};

#pragma code_seg(".text$00794BF0")
bool cSC4WinResizableOutline_00794BF0::GZPaint()
{
	uint32_t color;
	if (mIsDragging)
		color = mDragColor;
	else if (!mIsActive && !mIsHighlighted)
		color = mNormalColor;
	else
		color = mActiveColor;

	if (mBuffer->Lock(0x8004))
	{
		cRZRect area(mArea.left, mArea.top, mArea.right - 1, mArea.bottom - 1);
		mBuffer->DrawLine(area.left, area.top, area.left, area.bottom, color, 1);
		mBuffer->DrawLine(area.left, area.top, area.right, area.top, color, 1);
		mBuffer->DrawLine(area.right, area.top, area.right, area.bottom, color, 1);
		mBuffer->DrawLine(area.left, area.bottom, area.right, area.bottom, color, 1);
		mBuffer->Unlock(0x8004);
	}
	if (mIsDragging)
	{
		cRZString text;
		text.Sprintf("%u x %u", mArea.Width() - 2, mArea.Height() - 2);
		int oldMode = mFont->GetDrawMode();
		mFont->SetDrawMode(1);
		mFont->DrawText(mBuffer, 8, 8, text.data(), text.size(), color, 0x8000000, 0, 0);
		mFont->SetDrawMode(oldMode);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
