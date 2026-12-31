// flags: o1
// HTML parser state-machine glue (class name and member names inferred from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"
#include "cHTMLElement.h"
#include "cHtmlSink.h"

#define FLD(T, off) (*(T *)((char *)this + (off)))

class cHTMLDocument
{
public:
	char unknown_0x00[0x28];
	bool dirty;           // +0x28
	char pad_0x29[0xe8 - 0x29];
	int state;            // +0xE8

	void GetToken(int flag);                   // 0x00905CF0
	bool ParseTR(int arg);                 // 0x009064B0
	bool SkipUntilToken(int c);                     // 0x009065C5
	bool ParseDIVActual(int arg, int c, int flag);  // 0x009065FD
	bool ParseSELECT(int arg);                  // 0x00906AFF
	bool StateB(int arg);                  // 0x0090689F
	bool StateC(int arg);                  // 0x00907D6B
	bool StateD(int arg);                  // 0x008FF82E

	bool ParseINLINE(cHTMLElement *item);        // 0x00907CCA (F907CCA)
	void InsertTextSegment(void *dst, cHTMLElement *item);  // 0x008FE6E2
	bool SkipA(cHtmlSink *sink);
	bool ListA(cHtmlSink *sink);
	bool ListB(cHtmlSink *sink);
	bool ItemC(cHtmlSink *sink);
	bool ParseX();
	bool ParseBLOCK(cHTMLElement *item);  // 0x00907135 (F907135)
	bool ParseV(cHtmlSink *sink);
	bool ParseU(cHtmlSink *sink);
	bool ParseY(cHTMLElement *item);
	bool ParseZ(cHtmlSink *sink);
	bool ParseW(int arg);
	bool FindAttribute(const char *name, cRZString *out, int flag);  // 0x0090072C
	bool SkipTo(int c);
	bool Reload();
	void Reset();   // 0x00902D28
	void Update();  // 0x00900E5F
	bool IsEqualsToken();
	bool EndTagA(int arg);
	bool EndTagB(int arg);
	bool EndTagC(int arg);
	bool TokenAny(int arg);
	bool DispatchA(int arg);
	bool M906E94();
	bool Fn90092D();
	bool Fn900D78();
	bool Fn900C31();

	bool DispatchB(int arg);
};

#pragma code_seg(".text$00906E94")
bool cHTMLDocument::M906E94()
{
	if (state == 6)
		GetToken(1);
	for (;;)
	{
		switch (state)
		{
		case 7:
			return true;
		case 0xa:
			ParseX();
			break;
		case 0xc:
			Fn90092D();
			break;
		case 0xd:
			SkipUntilToken(0xe);
			break;
		case 0xf:
			Fn900D78();
			break;
		case 0x10:
			Fn900C31();
			break;
		case 0x11:
			break;
		case 0x39:
			SkipUntilToken(0x3a);
			break;
		case 0x3c:
			IsEqualsToken();
			break;
		default:
			dirty = true;
			return true;
		}
		GetToken(1);
	}
}
#pragma code_seg()
