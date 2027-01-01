// flags: o1
// cHtmlParserView: the framework's HTML document class (cHTMLDocument in the Mac build), as far as ParseSpan needs it.
#include <stddef.h>
#include <string>
#include <set>
#include <hash_map>
#include "cRZString.h"

class cHtmlItem
{
public:
	virtual ~cHtmlItem();
	char pad_0x04[0x24];
};

class cHtmlContainer : public cHtmlItem
{
public:
	cHtmlContainer(int id);   // 0x008FECBD
};

class cHtmlItem23 : public cHtmlContainer
{
public:
	cHtmlItem23();   // 0x008FEE00
};

class cHtmlSink
{
public:
	virtual ~cHtmlSink();
	virtual void Add(cHtmlItem *item);
};

class cGraphicSystem
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual uint32_t MakeColor(long red, long green, long blue);   // +0x88
};

struct cRZStringHash
{
	int operator()(const cRZString &key) const   // 0x008FE87E
	{
		int sum = 0;
		const char *character = key.begin();
		for (int left = key.size(); left > 0; --left)
			sum += *character++;
		return sum;
	}
};

// the text attributes that are kept on a stack while tags nest
struct tFontAttributes
{
	cRZString family;
	uint32_t fontID;     // +0x14
	uint32_t size;       // +0x18
	uint32_t color;      // +0x1C
	uint32_t flags;      // +0x20: 4 underlined, 8 struck out
};

extern std::set<int> gTagSet00B6250C;
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);   // 0x008FEE4A
extern "C" int __cdecl sscanf(const char *, const char *, ...);
extern "C" int __cdecl atoi(const char *);

class cHtmlParserView
{
public:
	void Step(int flag);                                       // 0x00905CF0
	bool Token(int tag);                                       // 0x009065C5
	bool AddChild(cHtmlItem *item);                            // 0x00907CCA
	bool AddChild2(cHtmlItem *item);                           // 0x00907135
	bool ParseSpan(cHtmlSink *sink);                           // 0x009075FD
	void EndTagX(const char *function, const char *tag);       // 0x008FF7FD
	bool TryAttr(const char *name, cRZString &value, bool remove);   // 0x0090072C
	void Reset();                                              // 0x00902D28: saves the text attributes
	void Update();                                             // 0x00900E5F: restores them

private:
	typedef std::hash_map<cRZString, cRZString, cRZStringHash> tAttributes;

	char pad_0x00[0x3C];
	cGraphicSystem *graphicSystem;   // +0x3C
	char pad_0x40[0xE8 - 0x40];
	int state;                       // +0xE8
	char pad_0xEC[0x114 - 0xEC];
	tAttributes attributes;          // +0x114, of the tag read last
	char pad_0x128[0x130 - 0x128];
	tFontAttributes font;            // +0x130
};

#pragma code_seg(".text$0090072C")
bool cHtmlParserView::TryAttr(const char *name, cRZString &value, bool remove)
{
	tAttributes::iterator attribute = attributes.find(name);
	if (attribute != attributes.end())
	{
		value = attribute->second;
		if (remove)
			attributes.erase(attribute);
		return true;
	}
	value.erase(0, std::string::npos);
	return false;
}

#pragma code_seg(".text$009075FD")
bool cHtmlParserView::ParseSpan(cHtmlSink *sink)
{
	cRZString style;
	bool ok = true;
	cHtmlItem23 *item = new cHtmlItem23;
	Reset();
	if (TryAttr("STYLE", style, true))
	{
		uint32_t start = 0;
		uint32_t colon;
		while ((colon = style.find(':', start)) != std::string::npos)
		{
			uint32_t semi = style.find(';', colon);
			// both arms are the same: the condition leaves no code, but only with it does cl keep start in a register as the
			// original does. Found by its bytes; what the original source had here is not known.
			// codegen-only: both arms are the same length, so the test changes nothing and cl removes it. Inferred: the binary shows no test;
			// only its registers (start and the zero in ebx, the jump into the loop) point to one more use of start here.
			cRZString key(style.substr(start, ok ? colon - start : colon - start));
			cRZString val(style.substr(colon + 1, semi - colon - 1));
			key.Trim();
			key.MakeLower();
			val.Trim();
			val.MakeLower();
			if (key == "color")
			{
				uint32_t color = 0;
				if (sscanf(val.c_str(), "#%lx", &color) == 1)
					font.color = color;
				else
				{
					long r, g, b;
					if (sscanf(val.c_str(), "rgb(%ld,%ld,%ld)", &r, &g, &b) == 3)
					{
						font.color = graphicSystem->MakeColor(r, g, b);
					}
				}
			}
			else if (key == "text-decoration")
			{
				if (val == "none")
					font.flags &= ~4u;
				else if (val == "underline")
					font.flags |= 4;
				else if (val == "line-through")
					font.flags |= 8;
			}
			else if (key == "font-family")
			{
				font.family = val;
				font.fontID = 0;
			}
			else if (key == "font-size")
			{
				key.MakeLower();
				if (key.find("px", 0) != std::string::npos || key.find("pt", 0) != std::string::npos)
					font.size = atoi(key.c_str());
				uint32_t *size = &font.size;
				if (!(*size > 0 && *size < 0x100))
					*size = 14;
			}
			if (semi == std::string::npos)
				break;
			start = semi + 1;
			if (start >= style.size())
				break;
		}
	}
	EndTagX("ParseSPAN", "SPAN");
	for (;;)
	{
		Step(0);
		int t = state;
		if (IsInTagSet(t, gTagSet00B624E8))
		{
			AddChild(item);
			continue;
		}
		if (IsInTagSet(t, gTagSet00B6250C))
		{
			AddChild2(item);
			continue;
		}
		break;
	}
	if (state != 0x47)
		ok = Token(0x47);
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
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cElemF90/Html90_b.cpp
// merge-vas: 009075FD
