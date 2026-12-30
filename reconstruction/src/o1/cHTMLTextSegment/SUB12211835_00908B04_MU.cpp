// flags: o1
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

// font manager service 0x20673960 (smart pointer ctor 0x005D4920, dtor 0x005D4950)
class cIGZFontManager_00908B04 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00908B04() = 0; virtual void vfn_0x10_00908B04() = 0; virtual void vfn_0x14_00908B04() = 0;
	virtual void vfn_0x18_00908B04() = 0; virtual void vfn_0x1c_00908B04() = 0; virtual void vfn_0x20_00908B04() = 0;
	virtual void vfn_0x24_00908B04() = 0; virtual void vfn_0x28_00908B04() = 0;
	virtual void *GetFont(const cIGZString &face, int style, int size, int weight, int create) = 0;   // +0x2C
};

struct G16FontPtr_00908B04
{
	cIGZFontManager_00908B04 *p;
	G16FontPtr_00908B04();     // 0x005D4920
	~G16FontPtr_00908B04();    // 0x005D4950
	cIGZFontManager_00908B04 *operator->() { return p; }
};

// the HTML view that maps the base and fixed font settings to face names
class cHTMLFontOwner_00908B04
{
public:
	virtual void vfn_0x00_00908B04() = 0; virtual void vfn_0x04_00908B04() = 0; virtual void vfn_0x08_00908B04() = 0; virtual void vfn_0x0c_00908B04() = 0;
	virtual void vfn_0x10_00908B04() = 0; virtual void vfn_0x14_00908B04() = 0; virtual void vfn_0x18_00908B04() = 0; virtual void vfn_0x1c_00908B04() = 0;
	virtual void vfn_0x20_00908B04() = 0; virtual void vfn_0x24_00908B04() = 0; virtual void vfn_0x28_00908B04() = 0; virtual void vfn_0x2c_00908B04() = 0;
	virtual void vfn_0x30_00908B04() = 0; virtual void vfn_0x34_00908B04() = 0; virtual void vfn_0x38_00908B04() = 0; virtual void vfn_0x3c_00908B04() = 0;
	virtual void vfn_0x40_00908B04() = 0; virtual void vfn_0x44_00908B04() = 0; virtual void vfn_0x48_00908B04() = 0; virtual void vfn_0x4c_00908B04() = 0;
	virtual void vfn_0x50_00908B04() = 0; virtual void vfn_0x54_00908B04() = 0;
	virtual void GetProportionalFont(cRZString &face, uint32_t *size) = 0;   // +0x58
	virtual void GetFixedFont(cRZString &face, uint32_t *size) = 0;          // +0x5C
};

struct sFontSpec_00908B04
{
	int pad_0x00;
	std::string faces;   // +0x04, comma separated face names
	int pad_0x10;
	int style;           // +0x14 (bit 0: proportional, bit 1: fixed)
	int size;            // +0x18
	int pad_0x1c;
	int weight;          // +0x20
};

#pragma code_seg(".text$00908B04")
void *__stdcall F908B04_00908B04(cHTMLFontOwner_00908B04 *owner, const sFontSpec_00908B04 *spec)
{
	G16FontPtr_00908B04 fonts;
	void *font;
	if (!spec->faces.empty())
	{
		cRZString face;
		unsigned start = 0;
		unsigned end = spec->faces.find(',', 0);
		for (;;)
		{
			if (end >= spec->faces.size())
				end = spec->faces.size();
			face.assign(spec->faces.data() + start, end - start);
			font = fonts->GetFont(face, 0, spec->size, spec->weight, 1);
			if (font)
				return font;
			if (end >= spec->faces.size())
				break;
			start = end + 1;
			// (the original passes the position as the character and ',' as the position)
			end = spec->faces.find(start, ',');
		}
	}
	else if (spec->style & 1)
	{
		cRZString face;
		uint32_t baseSize;
		owner->GetProportionalFont(face, &baseSize);
		return fonts->GetFont(face, 0, spec->size, spec->weight, 1);
	}
	else if (spec->style & 2)
	{
		cRZString face;
		uint32_t fixedSize;
		owner->GetFixedFont(face, &fixedSize);
		return fonts->GetFont(face, 0, spec->size, spec->weight, 1);
	}
	return fonts->GetFont(cRZString(), spec->style, spec->size, spec->weight, 1);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
