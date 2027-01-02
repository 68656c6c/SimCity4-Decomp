// flags: o1
// HTML parser state-machine glue (names inferred, except the methods known from the Mac builds, from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"
#include "cBrowserString.h"
#include "cHTMLAnchor.h"
#include "cHTMLBODY.h"
#include "cHTMLDocument.h"
#include "cIGZWWWSystem.h"
#include "cRZURL.h"
#include "cHtmlSink.h"

extern std::set<int> gTagSet00B6250C;
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

extern int gHtml62490, gHtml62498, gHtml6249c;
#define FLD(T, off) (*(T *)((char *)this + (off)))

struct cStrTmp
{
	cStrTmp();   // 0x00578390
	void *vt;
	std::string str;
	unsigned rc;
};

struct cPtrVec { void PushBack(cHTMLAnchor *const &p); };   // 0x008FF785

class cHtmlItem22 : public cHTMLContainerElement
{
public:
	cHtmlItem22();   // 0x008FECF8
};

class cHtmlItem17 : public cHTMLContainerElement
{
public:
	cHtmlItem17();   // 0x008FEDAC
	char unknown_0x28[4];
	cBrowserString *SetName(const cRZString &s);   // 0x00900519
};

#pragma code_seg(".text$009066A3")
bool cHTMLDocument::ParseBlock(cHtmlSink *sink)
{
	bool ok = true;
	cHTMLContainerElement *item = new cHTMLContainerElement(8);
top:
	GetToken(1);
	if (state == 0x97)
	{
		ListB((cHtmlSink *)item);
		goto top;
	}
	if (state == 0x99)
	{
		ListA((cHtmlSink *)item);
		goto top;
	}
	if (IsInTagSet(state, gTagSet00B6250C))
	{
		ParseBLOCK(item);
		goto top;
	}
	if ((state == 0x6e || (ok = SkipUntilToken(0x6e))) && item->HasChildren())
	{
		sink->Add(item);
		return ok;
	}
	if (item)
		delete item;
	return ok;
}

#pragma code_seg(".text$00906985")
bool cHTMLDocument::ParseBlock2(cHTMLElement *item)
{
	bool ok = true;
	Reset();
	int next = state + 1;
	switch (state)
	{
	case 0x28:
	case 0x2a:
	case 0x2c:
	case 0x2e:
		FLD(std::string, 0x134).erase(0, (unsigned)-1);
		FLD(int, 0x144) = 10;
		break;
	case 0x24:
		FLD(int, 0x150) |= (int)ok;
		break;
	case 0x22:
	case 0x26:
	case 0x30:
		FLD(int, 0x150) |= 2;
		break;
	case 0x32:
	case 0x34:
		break;
	default:
		ok = false;
	}
	GetToken(0);
	while (IsInTagSet(state, gTagSet00B624E8))
	{
		ParseINLINE(item);
		GetToken(0);
	}
	if (state != next)
		SkipUntilToken(next);
	Update();
	return ok;
}

#pragma code_seg(".text$009074D3")
bool cHTMLDocument::ParseMAP(cHtmlSink *sink)
{
	bool ok;
	cHtmlItem17 *item = new cHtmlItem17;
	cStrTmp tmp;
	if (FindAttribute("NAME", (cRZString *)&tmp, 1))
		item->SetName(*(cRZString *)&tmp);
	EndTagX("ParseMAP", "MAP");
	GetToken(0);
	if (state == 0x9b)
	{
		do
		{
			ok = ParseAREA(item);
			GetToken(0);
		} while (state == 0x9b);
	}
	else if (IsInTagSet(state, gTagSet00B6250C))
	{
		do
		{
			ok = ParseBLOCK(item);
			GetToken(0);
		} while (IsInTagSet(state, gTagSet00B6250C));
	}
	else
		ok = false;
	if (state != 0x3f)
		SkipUntilToken(0x3f);
	if (ok)
	{
		sink->Add(item);
		return true;
	}
	if (item)
		delete item;
	return false;
}

#pragma code_seg(".text$009079A8")
bool cHTMLDocument::ParseList2(cHtmlSink *sink)
{
	cHtmlItem22 *item = new cHtmlItem22;
	for (;;)
	{
		GetToken(0);
		int t = state;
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
	FLD(bool, 0x2a) = true;
	if (state != 0x4b && !SkipUntilToken(0x4b))
	{
		if (item)
			delete item;
		return false;
	}
	sink->Add(item);
	return true;
}

#pragma code_seg(".text$00906ACD")
bool cHTMLDocument::TokenEq()
{
	cStrTmp tmp;
	return SkipUntilToken(0x3d);
}

#pragma code_seg(".text$00907C3E")
bool cHTMLDocument::ParseSPECIAL(int arg)
{
	switch (state)
	{
	case 0x36: return ParseA((cHtmlSink *)arg);
	case 0x38: return ParseIMG(arg);
	case 0x39: return SkipUntilToken(0x3a);
	case 0x3b: return F8FF725(arg);
	case 0x3c: return TokenEq();
	case 0x3e: return ParseMAP((cHtmlSink *)arg);
	case 0x40: return SkipUntilToken(0x41);
	case 0x42: return SkipUntilToken(0x43);
	case 0x44: return SkipUntilToken(0x45);
	case 0x46: return ParseSPAN((cHtmlSink *)arg);
	case 0x48: return SkipUntilToken(0x49);
	case 0x4a: return ParseList2((cHtmlSink *)arg);
	}
	return false;
}

#pragma code_seg(".text$00907A47")
bool cHTMLDocument::ParseA(cHtmlSink *sink)
{
	cRZString str;
	bool ok = true;
	bool found = false;
	cHTMLAnchor *item = new cHTMLAnchor;
	if (FindAttribute("HREF", &str, 1))
	{
		item->SetHRef(str);
		if (documentURL)
		{
			cRZURL url;
			url.ChangeURL(str, documentURL);
			item->SetFullURL(url.GetFullURL());
		}
		found = true;
	}
	if (FindAttribute("NAME", &str, 1))
	{
		item->SetName(str);
		FLD(cPtrVec, 0xc8).PushBack(item);
	}
	EndTagX("ParseA", "A");
	Reset();
	FLD(bool, 0x155) = true;
	if (found)
	{
		int v;
		cIGZWWWSystem *web = system;
		if (web && item->fullURL && web->IsVisitedURL(*item->fullURL))
		{
			cHTMLBODY *root = body;
			v = root ? root->visitedLinkColor : gHtml62498;
		}
		else
		{
			cHTMLBODY *root = body;
			v = root ? root->linkColor : gHtml62490;
		}
		FLD(int, 0x150) |= 4;
		FLD(int, 0x14c) = v;
	}
	for (;;)
	{
		GetToken(0);
		int t = state;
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
	if (state != 0x37)
		ok = SkipUntilToken(0x37);
	Update();
	if (!ok)
	{
		if (item)
			delete item;
		return false;
	}
	sink->Add(item);
	return true;
}

#pragma code_seg()
