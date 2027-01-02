// flags: o1
#include <utility>
#include "cGZWinGrid.h"

struct cF121Ent
{
	int32_t kind, b, a;
	cIGZUnknown *obj;
	int32_t p, q, r;
	cF121Ent(int32_t k, int32_t bb, int32_t aa, cIGZUnknown *o, int32_t x, int32_t y);   // 0x009A5C6F
};
struct cF121Pool { void *Allocate(); };   // 0x005A6290
extern cF121Pool gF121FmtPool;   // 0x00B17BEC
extern cF121Pool gF121EntryPool;   // 0x00B17C0C
struct cF121Fmt0
{
	cIGZUnknown *font;
	int32_t colors[6];
	uint8_t b1C, b1D, b1E, b1F;
	int32_t f20;
	cF121Fmt0();   // 0x009A5BF2
	static void *operator new(size_t) { return gF121FmtPool.Allocate(); }
};
struct cF121Entry
{
	cF121Entry() { w0 = 0; w1 = 0; w2 = 0; w3 = 0; fmt = 0; extra = 0; w6 = 0; }
	static void *operator new(size_t) { return gF121EntryPool.Allocate(); }
	int32_t w0, w1, w2, w3;
	cF121Fmt0 *fmt;
	cIGZUnknown *extra;
	int32_t w6;
};
struct cF172Set
{
	std::pair<void *, bool> Insert(const cF121Ent &e);   // 0x009A999D
};
#pragma code_seg(".text$009AA91A")
void cGZWinGrid::DoWindowAddition(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH)
{
	cF121Ent ent(1, column, row, win, 0, 0);
	win->AddRef();
	win->SendToBack();
	win->SetFlag(0x800, false);
	ChildAdd(win);
	reinterpret_cast<cF172Set *>(&windowCells)->Insert(ent);
	PlaceCellWindow(column, row, win, sizeW, sizeH);
}
#pragma code_seg()
struct cF172Str
{
	cF172Str();   // 0x00578390
	cF172Str(const cF172Str &src, uint32_t pos, uint32_t count);   // 0x00408BE0
	uint8_t d[0x14];
};
#pragma code_seg(".text$009AB46A")
bool cGZWinGrid::CopyCellData(int32_t fromColumn, int32_t fromRow, CellData *from, int32_t toColumn, int32_t toRow, CellData *to)
{
	cF121Entry *src = reinterpret_cast<cF121Entry *>(from);
	cF121Entry *dest = reinterpret_cast<cF121Entry *>(to);
	if (dest)
		DisposeOfCellData(toColumn, toRow, to, false);
	if (src->w0 == 1)
		return false;
	if (!dest)
		dest = new cF121Entry;
	dest->w0 = src->w0;
	dest->w1 = toColumn;
	dest->w2 = toRow;
	dest->w3 = 0;
	dest->fmt = 0;
	dest->extra = 0;
	dest->w6 = src->w6;
	switch (src->w0)
	{
	case 2:
	{
		cF172Str *s = (cF172Str *)src->w3;
		dest->w3 = (int32_t)(s ? new cF172Str(*s, 0, (uint32_t)-1) : new cF172Str);
		break;
	}
	case 4:
	{
		cIGZUnknown *o = (cIGZUnknown *)src->w3;
		if (o)
			o->AddRef();
		dest->w3 = (int32_t)o;
		break;
	}
	}
	if (src->fmt)
	{
		dest->fmt = new cF121Fmt0;
		*dest->fmt = *src->fmt;
		if (dest->fmt->font)
			dest->fmt->font->AddRef();
	}
	return true;
}
#pragma code_seg()
