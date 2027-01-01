// flags: o1
// HTML parser state-machine glue (names inferred, except the methods known from the Mac builds, from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"
#include "cHTMLDocument.h"
#include "cHtmlSink.h"

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};
class cHtmlItemA : public cHTMLElement { public: cHtmlItemA(); };  // ctor 0x008FED20
class cHtmlItemB : public cHTMLElement { public: cHtmlItemB(); };  // ctor 0x008FED48
class cHtmlItemC : public cHTMLElement { public: cHtmlItemC(); };  // ctor 0x008FEDC4
class cHtmlItemF : public cHTMLElement
{
public:
	cHtmlItemF();  // ctor 0x008FED0C
	int Count() { return (int)((*(char **)((char *)this + 0x20) - *(char **)((char *)this + 0x1c)) >> 2); }
};
class cHtmlItemG : public cHTMLElement
{
public:
	cHtmlItemG();  // ctor 0x008FED5C
	int Count() { return (int)((*(char **)((char *)this + 0x20) - *(char **)((char *)this + 0x1c)) >> 2); }
};
extern std::set<int> gTagSet00B6250C;
class cHtmlItemE : public cHTMLElement
{
public:
	cHtmlItemE();  // ctor 0x008FEDEC
	int *Begin() { return *(int **)((char *)this + 0x1c); }
	int *End() { return *(int **)((char *)this + 0x20); }
};
int MakeOutputStyle(cRZString *s);     // 0x008FE8D6 (cdecl)
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

struct cBrowserString
{
	char b[0x14];
	cBrowserString &operator=(const cBrowserString &other);  // 0x00424380
};
class cHtmlDoc
{
public:
	virtual ~cHtmlDoc();
	char body[0x40];
	cHtmlDoc(int a, int b, int c);  // 0x00908811
};
struct cRange
{
	int begin;
	int end;
};
extern int gHtml62490, gHtml62498, gHtml6249c;
#define FLD(T, off) (*(T *)((char *)this + (off)))

#pragma code_seg(".text$00906B90")
bool cHTMLDocument::EndTagA(int arg)
{
	if (state == 0x8b)
		GetToken(1);
	while (state == 0x93)
	{
		ParseTR(arg);
		GetToken(1);
	}
	if (state != 0x8c)
		dirty = true;
	return true;
}

#pragma code_seg(".text$00906BE1")
bool cHTMLDocument::EndTagB(int arg)
{
	GetToken(1);
	while (state == 0x93)
	{
		ParseTR(arg);
		GetToken(1);
	}
	if (state != 0x8e)
		dirty = true;
	return true;
}

#pragma code_seg(".text$00906C26")
bool cHTMLDocument::EndTagC(int arg)
{
	GetToken(1);
	while (state == 0x93)
	{
		ParseTR(arg);
		GetToken(1);
	}
	if (state != 0x8a)
		dirty = true;
	return true;
}

#pragma code_seg(".text$00906D22")
bool cHTMLDocument::TokenAny(int arg)
{
	return ParseDIVActual(arg, 0x7f, 1);
}

#pragma code_seg(".text$00906F1D")
bool cHTMLDocument::DispatchB(int arg)
{
	if (state == 0x69)
		return StateC(arg);
	if (state == 0x6b)
		return StateB(arg);
	return false;
}

#pragma code_seg(".text$00905EA7")
bool cHTMLDocument::SkipA(cHtmlSink *sink)
{
	GetToken(1);
	while (state == 0x86)
		GetToken(1);
	dirty = true;
	return true;
}

#pragma code_seg(".text$00905ED9")
bool cHTMLDocument::ListA(cHtmlSink *sink)
{
	bool ok = true;
	cHtmlItemA *item = new cHtmlItemA;
	GetToken(0);
top:
	if (IsInTagSet(state, gTagSet00B624E8))
	{
		ok = ParseINLINE(item);
		GetToken(0);
		if (ok)
			goto top;
	}
	if (state != 0x9a)
		dirty = true;
	if (!ok)
	{
		if (item)
			delete item;
	}
	else
		sink->Add(item);
	return ok;
}

#pragma code_seg(".text$00905F63")
bool cHTMLDocument::ListB(cHtmlSink *sink)
{
	bool ok = true;
	cHtmlItemB *item = new cHtmlItemB;
	GetToken(0);
top:
	if (IsInTagSet(state, gTagSet00B624E8))
	{
		ok = ParseINLINE(item);
		GetToken(0);
		if (ok)
			goto top;
	}
	if (state != 0x98)
		dirty = true;
	if (!ok)
	{
		if (item)
			delete item;
	}
	else
		sink->Add(item);
	return ok;
}

#pragma code_seg(".text$009060DF")
bool cHTMLDocument::ParseOPTION(cHtmlSink *sink)
{
	bool ok = true;
	cHtmlItemC *item = new cHtmlItemC;
	GetToken(0);
	if (state == 3)
	{
		InsertTextSegment(&field_0x100, item);
		sink->Add(item);
	}
	else
	{
		if (item)
			delete item;
		ok = false;
	}
	if (state != 0x50)
		dirty = true;
	return ok;
}

#pragma code_seg(".text$00906476")
bool cHTMLDocument::ParseX()
{
	GetToken(0);
	if (state == 3)
		FLD(cBrowserString, 0x98) = FLD(cBrowserString, 0x100);
	GetToken(1);
	if (state == 0xb)
		return true;
	return false;
}

#pragma code_seg(".text$009065C5")
bool cHTMLDocument::SkipUntilToken(int c)
{
	while (FLD(unsigned int, 0x194) < (unsigned int)(FLD(int, 0x188) - FLD(int, 0x184)))
	{
		GetToken(0);
		if (state == c)
			return true;
	}
	return false;
}

#pragma code_seg(".text$00905985")
bool cHTMLDocument::ParseTextDocument()
{
	cHtmlDoc *doc = FLD(cHtmlDoc *, 0x14);
	if (doc)
		delete doc;
	FLD(cHtmlDoc *, 0x14) = new cHtmlDoc(gHtml62490, gHtml62498, gHtml6249c);
	Reset();
	FLD(bool, 0x154) = true;
	InsertTextSegment(&FLD(char, 0x180), FLD(cHTMLElement *, 0x14));
	cRange *r = &FLD(cRange, 0x184);
	FLD(int, 0x194) = r->end - r->begin;
	Update();
	return true;
}

#pragma code_seg(".text$00906A5D")
bool cHTMLDocument::ParseY(cHTMLElement *item)
{
	Reset();
	FLD(int, 0x144) = 2;
	FLD(bool, 0x154) = true;
	GetToken(0);
	while (IsInTagSet(state, gTagSet00B624E8))
	{
		ParseINLINE(item);
		GetToken(0);
	}
	if (state != 0x68)
		SkipUntilToken(0x68);
	Update();
	return true;
}

#pragma code_seg(".text$00906D32")
bool cHTMLDocument::ParseDIV(int arg)
{
	cRZString tmp;
	int value = FLD(int, 0x158);
	if (FindAttribute("ALIGN", &tmp, 1))
		value = MakeOutputStyle(&tmp);
	return ParseDIVActual(arg, 0x70, value);
}

#pragma code_seg()
