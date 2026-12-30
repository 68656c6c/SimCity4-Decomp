// flags: o1
#include "cGZWinGrid.h"

class cIGZFont : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
};

// (the font service: slot 5 looks a font up by ID)
class cIGZFontSvc : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};
cIGZFontSvc *RZGetFontSvc();   // 0x00913C72

inline void SetUnset(int32_t &slot, int32_t v) { if (slot == 0x40000000) slot = v; }
inline void SetUnset(uint32_t &slot, uint32_t v) { if (slot == 0x40000000) slot = v; }
inline void SetUnsetB(uint8_t &slot, uint8_t unset, uint8_t v) { if (slot == unset) slot = v; }
#pragma optimize("y", off)
#pragma code_seg()
#pragma code_seg(".text$009A5CEE")
void cGZWinGrid::SetDefaultFormatting()
{
	CellFormat *f = &defaultFormat;
	if (!f->font)
	{
		f->font = RZGetFontSvc()->GetFont(0x68963C4C);
		if (f->font)
			f->font->AddRef();
	}
	uint32_t black = MakeFillColor(0, 0, 0);
	uint32_t white = MakeFillColor(0xFF, 0xFF, 0xFF);
	outlineColor = black;
	gridColorA = 0xFF000000;
	gridColorB = 0xFF000000;
	SetUnset(f->colors[0], black);
	SetUnset(f->colors[1], white);
	SetUnset(f->colors[4], white);
	SetUnset(f->colors[5], black);
	if (f->colors[2] == 0x40000000) f->colors[2] = MakeFillColor(0xC0, 0xC0, 0xC0);
	SetUnset(f->colors[3], white);
	SetUnsetB(f->wrap, 0xFF, 1);
	SetUnsetB(f->alignment, 0, 2);
	SetUnsetB(f->verticalAlignment, 0, 5);
	SetUnsetB(f->border, 0, 0);
	SetUnset(f->borderWidth, black);
	CellFormat *g = &headingFormat;
	if (!g->font)
	{
		g->font = RZGetFontSvc()->GetFont(0x68963C4C);
		if (g->font)
			g->font->AddRef();
	}
	SetUnset(g->colors[0], black);
	SetUnset(g->colors[1], white);
	SetUnset(g->colors[4], black);
	if (g->colors[5] == 0x40000000) g->colors[5] = MakeFillColor(0xDC, 0xDC, 0xFF);
	if (g->colors[2] == 0x40000000) g->colors[2] = MakeFillColor(0x80, 0x80, 0x80);
	if (g->colors[3] == 0x40000000) g->colors[3] = MakeFillColor(0xDC, 0xDC, 0xDC);
	SetUnsetB(g->wrap, 0xFF, 1);
	SetUnsetB(g->alignment, 0, 2);
	SetUnsetB(g->verticalAlignment, 0, 6);
	SetUnsetB(g->border, 0, 0);
	SetUnset(g->borderWidth, black);
}
#pragma code_seg()
#pragma optimize("", on)
