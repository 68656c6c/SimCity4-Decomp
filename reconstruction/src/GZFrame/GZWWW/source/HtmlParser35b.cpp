// flags: o1
// HTML parser state-machine glue (names inferred, except the methods known from the Mac builds, from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include <vector>
#include "cRZString.h"
#include "cHtmlSink.h"

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};

struct cBrowserString
{
	char b[0x14];
	cBrowserString();   // 0x00578390
	cBrowserString(const cBrowserString &src, unsigned pos = 0, unsigned count = (unsigned)-1);   // 0x00408BE0
	cBrowserString &operator=(const cBrowserString &other);  // 0x00424380
};
class cIfaceD8
{
public:
	virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
	virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
	virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
	virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
	virtual void s16(); virtual void s17(); virtual void s18();
	virtual void SetText(const cRZString &s);   // slot 19 (+0x4C)
};
struct cDocLike
{
	char unknown_0x00[0xd8];
	cIfaceD8 sub;
};
class cHtmlAreaItem : public cHTMLElement
{
public:
	cHtmlAreaItem();   // 0x008FECE0
	int shape;         // +0x28
};
class cHtmlImgItem : public cHTMLElement
{
public:
	cHtmlImgItem();    // 0x008FE60D
	char unknown_0x28[4];
	int &align() { return *(int *)((char *)this + 0x1c); }
	int &size() { return *(int *)((char *)this + 0x20); }
	int &value() { return *(int *)((char *)this + 0x24); }
	bool &percent() { return *(bool *)((char *)this + 0x28); }
};
class __declspec(novtable) cTmpStr
{
public:
	cTmpStr();   // 0x00578390 (same constructor as cRZString)
	virtual ~cTmpStr() {}
	std::string str;
	unsigned refCount;
};
class cURL
{
public:
	cURL();   // 0x008216E0
	void Resolve(cRZString *rel, cBrowserString *base);   // 0x00823A90
	cRZString *Get();   // 0x008216C0
	~cURL();   // 0x008128A0
	char unknown_0x00[0xc0];
};
class cViewVt
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
	virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
	virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void SetSrc(void *dst, cRZString *src);   // slot 16 (+0x40)
};
class cHtmlImageItem : public cHTMLElement
{
public:
	cHtmlImageItem();   // 0x0090850E
	char pad_0x28[0x3c - 0x28];
	cBrowserString *SetAlt(const cBrowserString &s);   // 0x00900519
};
class cHtmlLinkItem : public cHTMLElement
{
public:
	cHtmlLinkItem();   // 0x0090856D
	char unknown_0x28[4];
};
class cHtmlMetaItem : public cHTMLElement
{
public:
	cHtmlMetaItem();   // 0x009085A7
	cBrowserString *SetName(const cBrowserString &s);      // 0x0090053E
	cBrowserString *SetContent(const cBrowserString &s);   // 0x00900563
	cBrowserString *SetEquiv(const cBrowserString &s);     // 0x00900588
	cBrowserString *&content() { return *(cBrowserString **)((char *)this + 0x20); }
};
int MakeRelativeToTextAlignmentStyle(cRZString *s);   // 0x008FE92B (cdecl)
unsigned long RZStringToULong(const char *s);   // 0x0090FE93
extern int gHtml62490, gHtml62494, gHtml62498, gHtml6249c;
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
	bool Init(cIGZUnknown *a, cIGZUnknown *b, const cRZString &c);   // 0x009007CA
	bool SetBaseURL(const cRZString &s);   // 0x00900302
	bool ParseAREA(cHtmlSink *sink);   // 0x0090083A
	bool ParseBASE();   // 0x0090092D
	bool ParseHR(cHtmlSink *sink);    // 0x0090097A
	void EndTagX(const char *a, const char *b);   // 0x008FF7FD
	bool ParseMETA();   // 0x00900D78
	bool ParseIMG(cHtmlSink *sink);    // 0x00900A58
	bool ParseLINK();   // 0x00900C31
};

#pragma code_seg(".text$00900302")
bool cHTMLDocument::SetBaseURL(const cRZString &s)
{
	cBrowserString *p = FLD(cBrowserString *, 0xb8);
	if (p)
		*p = (const cBrowserString &)s;
	else
		FLD(cBrowserString *, 0xb8) = new cBrowserString((const cBrowserString &)s);
	FLD(cDocLike *, 0x2c)->sub.SetText(s);
	return true;
}

#pragma code_seg(".text$009007CA")
bool cHTMLDocument::Init(cIGZUnknown *a, cIGZUnknown *b, const cRZString &c)
{
	if (!FLD(bool, 0x18))
	{
		FLD(bool, 0x18) = true;
		FLD(cIGZUnknown *, 0x2c) = a;
		a->AddRef();
		FLD(cIGZUnknown *, 0x30) = b;
		if (b)
			b->AddRef();
		SetBaseURL(c);
		FLD(int, 0x144) = 1;
		FLD(int, 0x148) = FLD(int, 0x1b4);
		FLD(int, 0x14c) = gHtml62494;
		FLD(int, 0x150) = 0;
		FLD(bool, 0x154) = false;
		FLD(bool, 0x155) = false;
	}
	return true;
}

#pragma code_seg(".text$0090083A")
bool cHTMLDocument::ParseAREA(cHtmlSink *sink)
{
	cHtmlAreaItem *item = new cHtmlAreaItem;
	cRZString attr;
	if (FindAttribute("SHAPE", &attr, 1))
	{
		attr.MakeUpper();
		if (attr == "DEFAULT")
			item->shape = 1;
		else if (attr == "RECT")
			item->shape = 2;
		else if (attr == "CIRCLE")
			item->shape = 3;
		else if (attr == "POLY")
			item->shape = 4;
	}
	EndTagX("ParseAREA", "AREA");
	sink->Add(item);
	return true;
}

#pragma code_seg(".text$0090092D")
bool cHTMLDocument::ParseBASE()
{
	cRZString attr;
	if (FindAttribute("HREF", &attr, 1))
		SetBaseURL(attr);
	return true;
}

#pragma code_seg(".text$0090097A")
bool cHTMLDocument::ParseHR(cHtmlSink *sink)
{
	cHtmlImgItem *item = new cHtmlImgItem;
	sink->Add(item);
	cRZString attr;
	if (FindAttribute("ALIGN", &attr, 1))
		item->align() = MakeRelativeToTextAlignmentStyle(&attr);
	if (FindAttribute("SIZE", &attr, 1))
		item->size() = RZStringToULong(attr.c_str());
	if (FindAttribute("WIDTH", &attr, 1))
	{
		size_t pos = attr.find('%');
		if (pos < attr.size())
		{
			item->percent() = true;
			attr.erase(pos);
		}
		item->value() = RZStringToULong(attr.c_str());
	}
	return true;
}

#pragma code_seg(".text$0090053E")
cBrowserString *cHtmlMetaItem::SetName(const cBrowserString &s)
{
	cBrowserString *p = new cBrowserString;
	FLD(cBrowserString *, 0x1c) = p;
	return &(*p = s);
}

#pragma code_seg(".text$00900563")
cBrowserString *cHtmlMetaItem::SetContent(const cBrowserString &s)
{
	cBrowserString *p = new cBrowserString;
	FLD(cBrowserString *, 0x20) = p;
	return &(*p = s);
}

#pragma code_seg(".text$00900588")
cBrowserString *cHtmlMetaItem::SetEquiv(const cBrowserString &s)
{
	cBrowserString *p = new cBrowserString;
	FLD(cBrowserString *, 0x24) = p;
	return &(*p = s);
}

#pragma code_seg(".text$00900D78")
bool cHTMLDocument::ParseMETA()
{
	cHtmlMetaItem *item = new cHtmlMetaItem;
	cHTMLElement **pi = (cHTMLElement **)&item;
	cTmpStr attr;
	if (FindAttribute("NAME", (cRZString *)&attr, 1))
		item->SetName((const cBrowserString &)attr);
	if (FindAttribute("CONTENT", (cRZString *)&attr, 1))
		item->SetContent((const cBrowserString &)attr);
	if (FindAttribute("HTTP-EQUIV", (cRZString *)&attr, 1))
		item->SetEquiv((const cBrowserString &)attr);
	EndTagX("ParseMETA", "META");
	if (!item->content())
	{
		delete item;
		return false;
	}
	FLD(std::vector<cHTMLElement *>, 0xac).push_back(*pi);
	return true;
}

#pragma code_seg(".text$00900519")
cBrowserString *cHtmlImageItem::SetAlt(const cBrowserString &s)
{
	cBrowserString *p = new cBrowserString;
	FLD(cBrowserString *, 0x28) = p;
	return &(*p = s);
}

#pragma code_seg(".text$00900A58")
bool cHTMLDocument::ParseIMG(cHtmlSink *sink)
{
	cRZString alt;
	cRZString src;
	cRZString res;
	if (FindAttribute("SRC", &src, 1))
	{
		cHtmlImageItem *item = new cHtmlImageItem;
		if (FLD(cBrowserString *, 0xb8))
		{
			cURL u;
			u.Resolve(&src, FLD(cBrowserString *, 0xb8));
			(cBrowserString &)res = (const cBrowserString &)*u.Get();
		}
		if (FindAttribute("ALT", &alt, 1))
			item->SetAlt((const cBrowserString &)alt);
		if (FindAttribute("WIDTH", &alt, 1))
			*(int *)((char *)item + 0x2c) = RZStringToULong(alt.c_str());
		if (FindAttribute("HEIGHT", &alt, 1))
			*(int *)((char *)item + 0x30) = RZStringToULong(alt.c_str());
		if (FindAttribute("ALIGN", &alt, 1))
			*(int *)((char *)item + 0x34) = MakeRelativeToTextAlignmentStyle(&alt);
		*(int *)((char *)item + 0x38) = FLD(int, 0x158);
		EndTagX("ParseIMG", "IMG");
		sink->Add(item);
		((cViewVt *)this)->SetSrc((char *)item + 0x20, &res);
		return true;
	}
	return false;
}

#pragma code_seg(".text$00900C31")
bool cHTMLDocument::ParseLINK()
{
	cRZString attr;
	if (FindAttribute("HREF", &attr, 1))
	{
		cHtmlLinkItem *item = new cHtmlLinkItem;
		cHTMLElement **pi = (cHTMLElement **)&item;
		*(cBrowserString **)((char *)item + 0x24) = new cBrowserString((const cBrowserString &)attr);
		if (FLD(cBrowserString *, 0xb8))
		{
			cURL u;
			u.Resolve(&attr, FLD(cBrowserString *, 0xb8));
			*(cBrowserString **)((char *)item + 0x28) = new cBrowserString((const cBrowserString &)*u.Get());
		}
		*(bool *)((char *)item + 0x20) = !FindAttribute("REV", &attr, 1);
		if (FindAttribute("TITLE", &attr, 1))
			*(cBrowserString **)((char *)item + 0x1c) = new cBrowserString((const cBrowserString &)attr);
		FLD(std::vector<cHTMLElement *>, 0xbc).push_back(*pi);
	}
	return true;
}

#pragma code_seg()
