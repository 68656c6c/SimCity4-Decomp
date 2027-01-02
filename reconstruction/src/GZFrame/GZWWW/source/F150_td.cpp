// flags: o1
// HTML parser state-machine glue (class name and member names inferred from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"
#include "cHTMLDocument.h"

class cHTMLElement
{
public:
	virtual ~cHTMLElement();
	char body[0x24];
};
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

#define FLD(T, off) (*(T *)((char *)this + (off)))

struct cUIntVec
{
	unsigned *s, *f, *e;
	void PushBack(const unsigned &v);   // 0x008FF7B6
	bool empty() const { return s == f; }
	unsigned back() const { return f[-1]; }
	void pop_back() { --f; }
};
struct GSizeSpec { int a, b; };
void ParseSizeSpec(const cRZString &s, GSizeSpec *out);   // 0x0090A9EE (cdecl)
int ParseHAlign(cRZString *s);   // 0x008FE8D6 (cdecl)
extern std::set<int> gTagSet00B62518;
struct cPtrVecR
{
	unsigned s, f, e;
	void PushBack(cHTMLElement *const &p);   // 0x008FF785
	void PushBack2(const unsigned &p);
};
class cHtmlRow : public cHTMLElement
{
public:
	virtual void Insert(cHTMLElement *child);
	cPtrVecR kids;   // +0x28
	int f34;
	bool flag38;
};
class cHtmlRow;

struct cPtrVecX { int *b; int *e; bool Has() const { return (unsigned)(e - b) > 0; } };
class cHTMLContainerElement : public cHTMLElement
{
public:
	cHTMLContainerElement(int id);   // 0x008FECBD
	int Count() { return *(int **)((char *)this + 0x20) - *(int **)((char *)this + 0x1c); }
	bool Has() { return (unsigned)Count() > 0; }
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
};

class cHtmlCell : public cHTMLContainerElement
{
public:
	cHtmlCell();   // 0x00908781
	void SetColor34(const cRZString &s);   // 0x008FE68F
	void SetNowrap(const cRZString &s);   // 0x008FFF0A
	int valign;      // +0x28
	GSizeSpec size;  // +0x2c
	int f34;
	bool flag38;
	bool flag39;
};

#pragma code_seg(".text$009061DC")
bool cHTMLDocument::ParseTD(cHtmlRow *row)
{
	cHtmlCell *cell = new cHtmlCell;
	if (row->flag38)
	{
		cell->f34 = row->f34;
		cell->flag38 = true;
	}
	row->Insert(cell);
	row->kids.PushBack(cell);
	cRZString tmp;
	if (FindAttribute("VALIGN", &tmp, 1))
	{
		(&tmp)->MakeUpper();
		if ((std::string &)tmp == "TOP")
			cell->valign = 1;
		else if ((std::string &)tmp == "MIDDLE")
			cell->valign = 2;
		else if ((std::string &)tmp == "BOTTOM")
			cell->valign = 3;
		else if ((std::string &)tmp == "BASELINE")
			cell->valign = 4;
	}
	if (FindAttribute("WIDTH", &tmp, 1))
		ParseSizeSpec(*&tmp, &cell->size);
	if (FindAttribute("BGCOLOR", &tmp, 1))
		cell->SetColor34(*&tmp);
	if (FindAttribute("NOWRAP", &tmp, 1))
		cell->SetNowrap(*&tmp);
	int align = 0;
	if (FindAttribute("ALIGN", &tmp, 1))
		align = ParseHAlign(&tmp);
	unsigned *cur = &FLD(unsigned, 0x158);
	FLD(cUIntVec, 0x168).PushBack(*cur);
	*cur = align;
	EndTagX("ParseTD", "TD");
	for (;;)
	{
		GetToken(0);
		if (!IsInTagSet(state, gTagSet00B62518))
			break;
		ParseFLOW(cell);
	}
	if (state != 0x90)
		dirty = true;
	if (!FLD(cUIntVec, 0x168).empty())
	{
		*cur = FLD(cUIntVec, 0x168).back();
		FLD(cUIntVec, 0x168).pop_back();
	}
	return true;
}
#pragma code_seg()
