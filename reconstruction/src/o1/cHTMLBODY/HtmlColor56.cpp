// flags: o1
// HTML colour parsing: named colours (the 16 HTML 4 names) and "#RRGGBB" to
// a BGRA dword. IsHexDigit is a register-convention helper of the original,
// so it lives in this file with its caller.
#include <string>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

struct GColor
{
	unsigned char b, g, r, a;
};

void ParseHtmlColor(const cRZString &name, unsigned *out);   // 0x0090AA54
class cIGZGraphicSystem
{
public:
	virtual void G00(); virtual void G01(); virtual void G02(); virtual void G03();
	virtual void G04(); virtual void G05(); virtual void G06(); virtual void G07();
	virtual void G08(); virtual void G09(); virtual void G10(); virtual void G11();
	virtual void G12(); virtual void G13(); virtual void G14(); virtual void G15();
	virtual void G16(); virtual void G17(); virtual void G18(); virtual void G19();
	virtual void G20(); virtual void G21(); virtual void G22(); virtual void G23();
	virtual void G24(); virtual void G25(); virtual void G26(); virtual void G27();
	virtual void G28(); virtual void G29(); virtual void G30(); virtual void G31();
	virtual void G32(); virtual void G33();
	virtual unsigned ConvertRGBValueToNative(unsigned r, unsigned g, unsigned b);
};
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

// two attribute setter classes of the HTML items (names inferred)
class cHtmlColorItemA
{
public:
	void SetBgColor(const unsigned *c);         // 0x008FE5D1
	void SetColor44(const cRZString &name);     // 0x008FE64E
	char pad_0xad[0x2c];
	unsigned *bg2c;
};
class cHtmlColorItemB
{
public:
	void SetColor34(const cRZString &name);     // 0x008FE68F
	char pad_0xad[0x34];
	unsigned color34;
	bool flag38;
};
class cHtmlColorItemC
{
public:
	char pad_0xad[0x44];
	unsigned color44;
	bool flag48;
};

#pragma code_seg(".text$008FE5D1")
void cHtmlColorItemA::SetBgColor(const unsigned *c)
{
	bg2c = new unsigned(0xFF000000);
	*bg2c = *c;
}

#pragma code_seg(".text$008FE64E")
void cHtmlColorItemA::SetColor44(const cRZString &name)
{
	GColor c;
	*(unsigned *)&c = 0xFF000000;
	ParseHtmlColor(name, (unsigned *)&c);
	((cHtmlColorItemC *)this)->color44 = RZGetGraphicSystem()->ConvertRGBValueToNative(*(unsigned *)&c.r, *(unsigned *)&c.g, *(unsigned *)&c.b);
	((cHtmlColorItemC *)this)->flag48 = true;
}

#pragma code_seg(".text$008FE68F")
void cHtmlColorItemB::SetColor34(const cRZString &name)
{
	GColor c;
	*(unsigned *)&c = 0xFF000000;
	ParseHtmlColor(name, (unsigned *)&c);
	color34 = RZGetGraphicSystem()->ConvertRGBValueToNative(*(unsigned *)&c.r, *(unsigned *)&c.g, *(unsigned *)&c.b);
	flag38 = true;
}
#pragma code_seg()
