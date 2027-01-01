// flags: o1
// HTML parser state-machine glue (names inferred, except the methods known from the Mac builds, from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"
#include "cHtmlSink.h"

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};
class cHtmlItemD : public cHTMLElement { public: cHtmlItemD(); };  // ctor 0x008FEDD8
class cHtmlItemH : public cHTMLElement { public: cHtmlItemH(); };  // ctor 0x008FEE36
class cHtmlItemI : public cHTMLElement { public: cHtmlItemI(); virtual void Add(cHTMLElement *child); };  // ctor 0x008FED84
class cHtmlItemJ : public cHTMLElement { public: cHtmlItemJ(); };  // ctor 0x008FED98
extern std::set<int> gTagSet00B62518;
extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);   // 0x0090F574
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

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
	bool ListD(cHtmlSink *sink);   // 0x0090614F
	bool ParseTH(cHtmlSink *sink);   // 0x009063E6
	bool ParseLI(cHtmlSink *sink, int number);   // 0x00905FED
	bool AddChild3(cHTMLElement *item);   // 0x008FEEFA
	cHTMLElement *CreateBullet(int idx);   // 0x008FF8AB
	bool ParseOPTION(cHtmlSink *sink);
	bool ParseX();
	bool ParseBLOCK(cHTMLElement *item);  // 0x00907135 (F907135)
	bool ParseV(cHtmlSink *sink);
	bool ParseU(cHtmlSink *sink);
	bool ParseY(cHTMLElement *item);
	bool ParseSELECT(cHtmlSink *sink);
	bool ParseDIV(int arg);
	bool FindAttribute(const char *name, cRZString *out, int flag);  // 0x0090072C
	bool ParseTextDocument();
	void Reset();   // 0x00902D28
	void Update();  // 0x00900E5F
	bool IsEqualsToken();
	bool EndTagA(int arg);
	bool EndTagB(int arg);
	bool EndTagC(int arg);
	bool TokenAny(int arg);
	bool ParseFORMCTRL(int arg);
	bool DispatchB(int arg);
};

void RZSTLFree(void *p);   // 0x0090CF63
struct cStr14   // a cRZString-sized string object whose destructor only frees the buffer
{
	cStr14();    // 0x00578390
	~cStr14() { if (start) RZSTLFree(start); }
	void *vp;
	char *start, *fin, *eos;
	unsigned rc;
};

#pragma code_seg(".text$0090614F")
bool cHTMLDocument::ListD(cHtmlSink *sink)
{
	cHtmlItemD *item = new cHtmlItemD;
	cStr14 tmp;
	GetToken(0);
	while (IsInTagSet(state, gTagSet00B624E8))
	{
		ParseINLINE(item);
		GetToken(0);
	}
	if (state != 0x66)
		dirty = true;
	sink->Add(item);
	return true;
}

#pragma code_seg(".text$009063E6")
bool cHTMLDocument::ParseTH(cHtmlSink *sink)
{
	cHtmlItemH *item = new cHtmlItemH;
	sink->Add(item);
	cStr14 tmp;
	GetToken(0);
	while (IsInTagSet(state, gTagSet00B62518))
	{
		AddChild3(item);
		GetToken(0);
	}
	if (state != 0x92)
		dirty = true;
	return true;
}

#pragma code_seg(".text$00905FED")
bool cHTMLDocument::ParseLI(cHtmlSink *sink, int number)
{
	cRZString tmp;
	cHtmlItemI *item = new cHtmlItemI;
	sink->Add(item);
	if (number < 0)
	{
		cHTMLElement *x = CreateBullet(0);
		if (x)
			item->Add(x);
	}
	else
	{
		RZStringSprintf(&tmp, "%3d. ", number);
		InsertTextSegment(&tmp, item);
	}
	item->Add(new cHtmlItemJ);
	GetToken(0);
	while (IsInTagSet(state, gTagSet00B62518))
	{
		AddChild3(item);
		GetToken(0);
	}
	if (state != 0x96)
		dirty = true;
	return true;
}
#pragma code_seg()
