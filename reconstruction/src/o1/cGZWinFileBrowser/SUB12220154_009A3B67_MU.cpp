// flags: o1
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZRect.h"
#include "cRZString.h"

// The string-table service (0x22C2EB1F); only the slot used here is named.
class cIGZStringTableService_009A3B67 : public cIGZUnknown
{
public:
#define SLOT_009A3B67(n) virtual void vfn_##n() = 0;
	SLOT_009A3B67(0x0c) SLOT_009A3B67(0x10) SLOT_009A3B67(0x14) SLOT_009A3B67(0x18) SLOT_009A3B67(0x1c) SLOT_009A3B67(0x20) SLOT_009A3B67(0x24) SLOT_009A3B67(0x28)
	SLOT_009A3B67(0x2c) SLOT_009A3B67(0x30) SLOT_009A3B67(0x34) SLOT_009A3B67(0x38) SLOT_009A3B67(0x3c) SLOT_009A3B67(0x40) SLOT_009A3B67(0x44) SLOT_009A3B67(0x48)
	SLOT_009A3B67(0x4c) SLOT_009A3B67(0x50) SLOT_009A3B67(0x54) SLOT_009A3B67(0x58) SLOT_009A3B67(0x5c) SLOT_009A3B67(0x60) SLOT_009A3B67(0x64) SLOT_009A3B67(0x68)
	SLOT_009A3B67(0x6c) SLOT_009A3B67(0x70) SLOT_009A3B67(0x74) SLOT_009A3B67(0x78) SLOT_009A3B67(0x7c) SLOT_009A3B67(0x80) SLOT_009A3B67(0x84) SLOT_009A3B67(0x88)
	virtual cIGZString *FindString(uint32_t id) = 0;   // +0x8c
};
cIGZStringTableService_009A3B67 *GetStringTableService_009A3B67();   // 0x00913C72

class cIGZFont_009A3B67 : public cIGZUnknown
{
public:
	SLOT_009A3B67(0x0c) SLOT_009A3B67(0x10) SLOT_009A3B67(0x14) SLOT_009A3B67(0x18) SLOT_009A3B67(0x1c) SLOT_009A3B67(0x20) SLOT_009A3B67(0x24) SLOT_009A3B67(0x28)
	SLOT_009A3B67(0x2c) SLOT_009A3B67(0x30) SLOT_009A3B67(0x34) SLOT_009A3B67(0x38) SLOT_009A3B67(0x3c) SLOT_009A3B67(0x40) SLOT_009A3B67(0x44) SLOT_009A3B67(0x48)
	SLOT_009A3B67(0x4c) SLOT_009A3B67(0x50) SLOT_009A3B67(0x54) SLOT_009A3B67(0x58) SLOT_009A3B67(0x5c) SLOT_009A3B67(0x60) SLOT_009A3B67(0x64) SLOT_009A3B67(0x68)
	SLOT_009A3B67(0x6c) SLOT_009A3B67(0x70) SLOT_009A3B67(0x74) SLOT_009A3B67(0x78) SLOT_009A3B67(0x7c) SLOT_009A3B67(0x80) SLOT_009A3B67(0x84) SLOT_009A3B67(0x88)
	SLOT_009A3B67(0x8c) SLOT_009A3B67(0x90) SLOT_009A3B67(0x94) SLOT_009A3B67(0x98) SLOT_009A3B67(0x9c) SLOT_009A3B67(0xa0) SLOT_009A3B67(0xa4)
	virtual uint32_t CalculateCharsToFitInWidth(const char *text, uint32_t length, int32_t maxWidth, int32_t *width) = 0;   // +0xa8
	SLOT_009A3B67(0xac) SLOT_009A3B67(0xb0) SLOT_009A3B67(0xb4) SLOT_009A3B67(0xb8)
	virtual void TextArea(const char *text, uint32_t length, cRZRect *out) = 0;   // +0xbc
#undef SLOT
};

extern const char *gEllipsis_009A3B67;   // 0x00B17B10

#pragma code_seg(".text$009A3B67")
void __cdecl FitStringIntoWidth_009A3B67(cRZString &str, int32_t maxWidth, cIGZFont_009A3B67 *font)
{
	if (font && !str.empty())
	{
		uint32_t fitting = font->CalculateCharsToFitInWidth(str.data(), str.size(), maxWidth, 0);
		if (fitting == 0)
			str.erase();
		else if (fitting != str.size())
		{
			cIGZStringTableService_009A3B67 *strings = GetStringTableService_009A3B67();
			cIGZString *entry = strings ? strings->FindString(0x5377BE31) : 0;
			cRZString ellipsis;
			if (entry)
				ellipsis.assign(entry->Data(), entry->Strlen());
			else
				ellipsis = gEllipsis_009A3B67;
			cRZRect area;
			if (ellipsis.size())
				font->TextArea(ellipsis.data(), ellipsis.size(), &area);
			else
				area.Set(0, 0, 0, 0);
			if (area.Width() >= maxWidth)
				str.erase();
			else
			{
				fitting = font->CalculateCharsToFitInWidth(str.data(), str.size(), maxWidth - area.Width(), 0);
				str.erase(fitting);
				str.RTrim();
				str.append(ellipsis);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
