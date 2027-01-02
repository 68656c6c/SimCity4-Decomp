// flags: o1
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cIGZFont.h"

// The string-table service (0x22C2EB1F); only the slot used here is named.
class cIGZStringTableService_009A3B67 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0; virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0; virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0; virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0; virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0; virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0; virtual void vfn_0x80() = 0; virtual void vfn_0x84() = 0; virtual void vfn_0x88() = 0;
	virtual cIGZString *FindString(uint32_t id) = 0;   // +0x8c
};
cIGZStringTableService_009A3B67 *GetStringTableService_009A3B67();   // 0x00913C72

extern const char *gEllipsis_009A3B67;   // 0x00B17B10

#pragma code_seg(".text$009A3B67")
void __cdecl FitStringIntoWidth_009A3B67(cRZString &str, int32_t maxWidth, cIGZFont *font)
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
				font->TextArea(ellipsis.data(), ellipsis.size(), area);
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
