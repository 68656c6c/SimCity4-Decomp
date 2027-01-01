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
struct cPtrVecX { int *b; int *e; bool Has() const { return (unsigned)(e - b) > 0; } };
class cHtmlItemF : public cHTMLElement
{
public:
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
	cHtmlItemF();  // ctor 0x008FED0C
	int Count() { return (int)((*(char **)((char *)this + 0x20) - *(char **)((char *)this + 0x1c)) >> 2); }
};
class cHtmlItemG : public cHTMLElement
{
public:
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
	cHtmlItemG();  // ctor 0x008FED5C
	int Count() { return (int)((*(char **)((char *)this + 0x20) - *(char **)((char *)this + 0x1c)) >> 2); }
};
extern std::set<int> gTagSet00B6250C;
class cHtmlItemE : public cHTMLElement
{
public:
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
	cHtmlItemE();  // ctor 0x008FEDEC
	int *Begin() { return *(int **)((char *)this + 0x1c); }
	int *End() { return *(int **)((char *)this + 0x20); }
};
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

#define FLD(T, off) (*(T *)((char *)this + (off)))

#pragma code_seg(".text$00906C6B")
bool cHTMLDocument::ParseV(cHtmlSink *sink)
{
	cHtmlItemF *item = new cHtmlItemF;
	GetToken(0);
	for (;;)
	{
		int t = state;
		if (t == 0x3c)
			IsEqualsToken();
		else if (IsInTagSet(t, gTagSet00B6250C))
			ParseBLOCK(item);
		else if (IsInTagSet(t, gTagSet00B624E8))
			ParseINLINE(item);
		else
			break;
		GetToken(0);
	}
	if (state != 0x74)
		SkipUntilToken(0x74);
	if (item->Vec().Has())
		sink->Add(item);
	else if (item)
		delete item;
	return true;
}

#pragma code_seg(".text$00906D9B")
bool cHTMLDocument::ParseU(cHtmlSink *sink)
{
	cHtmlItemG *item = new cHtmlItemG;
	for (;;)
	{
		GetToken(0);
		int t = state;
		if (t == 0x3c)
		{
			IsEqualsToken();
			continue;
		}
		if (t == 0x75)
		{
			SkipUntilToken(0x76);
			continue;
		}
		if (IsInTagSet(t, gTagSet00B624E8))
		{
			ParseINLINE(item);
			continue;
		}
		if (IsInTagSet(t, gTagSet00B6250C))
		{
			ParseBLOCK(item);
			continue;
		}
		break;
	}
	if (state != 0x76)
		SkipUntilToken(0x76);
	if (item->Vec().Has())
		sink->Add(item);
	else if (item)
		delete item;
	return true;
}

#pragma code_seg(".text$00906E59")
bool cHTMLDocument::ParseFORMCTRL(int arg)
{
	switch (state)
	{
	case 0x4c:
		return StateD(arg);
	case 0x4d:
		return ParseSELECT(arg);
	case 0x55:
		return SkipUntilToken(0x56);
	case 0x57:
		return SkipUntilToken(0x58);
	case 0x53:
		return SkipUntilToken(0x54);
	}
	return false;
}

#pragma code_seg(".text$00906AFF")
bool cHTMLDocument::ParseSELECT(cHtmlSink *sink)
{
	bool ok = true;
	cHtmlItemE *item = new cHtmlItemE;
	for (;;)
	{
		GetToken(1);
		if (state == 0x4f)
		{
			ParseOPTION((cHtmlSink *)item);
			continue;
		}
		if (state == 0x51)
		{
			SkipUntilToken(0x52);
			continue;
		}
		break;
	}
	if (state != 0x4e)
		ok = SkipUntilToken(0x4e);
	if (ok && item->Vec().Has())
		sink->Add(item);
	else if (item)
		delete item;
	return ok;
}

#pragma code_seg()
