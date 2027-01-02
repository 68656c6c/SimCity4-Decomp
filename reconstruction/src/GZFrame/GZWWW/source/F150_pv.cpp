// flags: o1
// HTML parser state-machine glue (class name and member names inferred from the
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
extern std::set<int> gTagSet00B6250C;
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

#define FLD(T, off) (*(T *)((char *)this + (off)))

struct cPtrVecX { int *b; int *e; bool Has() const { return (unsigned)(e - b) > 0; } };
class cHTMLContainerElement : public cHTMLElement
{
public:
	cHTMLContainerElement(int id);   // 0x008FECBD
	int Count() { return *(int **)((char *)this + 0x20) - *(int **)((char *)this + 0x1c); }
	bool Has() { return (unsigned)Count() > 0; }
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
};

struct cStrTmp
{
	cStrTmp();   // 0x00578390
	void *vt;
	std::string str;
	unsigned rc;
};

class cHtmlItem02 : public cHTMLContainerElement
{
public:
	cHtmlItem02();   // 0x008FED70
	char unknown_0x28[4];
};

#pragma code_seg(".text$00906754")
bool cHTMLDocument::ParseTable(cHtmlSink *sink)
{
	static const int tab1[6] = { 9, 9, 9, 9, 9, 9 };
	static const int tab2[6] = { 0x28, 0x20, 0x1c, 0x18, 0x14, 0x10 };
	static const int tab3[6] = { 1, 1, 1, 1, 1, 1 };
	cStrTmp tmp;
	int k;
	switch (state)
	{
	case 0x59: k = 0; break;
	case 0x5b: k = 1; break;
	case 0x5d: k = 2; break;
	case 0x5f: k = 3; break;
	case 0x61: k = 4; break;
	case 0x63: k = 5; break;
	default:
		return false;
	}
	int next = state + 1;
	cHtmlItem02 *item = new cHtmlItem02;
	Reset();
	FLD(int, 0x144) = tab1[k];
	FLD(int, 0x148) = tab2[k];
	FLD(int, 0x150) = tab3[k];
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
	if (state != next)
		SkipUntilToken(next);
	Update();
	if (item->Vec().Has())
		sink->Add(item);
	else if (item)
		delete item;
	return true;
}

#pragma code_seg()
