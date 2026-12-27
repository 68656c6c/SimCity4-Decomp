// flags: o1
// Layout of one table row (in-game browser): in measure mode each cell is laid
// out in a copy of the context and the table's row height and column widths
// are updated; in place mode the cells are put at the computed column and row
// positions and merged into the row's area. Class names are inferred.
#include <algorithm>
#include <vector>
#include "gzcom.h"

struct cRZRect
{
	cRZRect() {}
	cRZRect(int32_t l, int32_t t, int32_t r, int32_t b) : left(l), top(t), right(r), bottom(b) {}
	int32_t left, top, right, bottom;
};

struct cHtmlCtx
{
	void Op515(int v, int limit);   // 0x008FE515
	void Op54E(int v, int limit);   // 0x008FE54E

	int pad00[3];
	int originX;       // +0x0C
	int originY;       // +0x10
	int pad14[2];
	int scrollX;       // +0x1C
	int scrollY;       // +0x20
	int pad24[4];
	int cursorX;       // +0x34
	int cursorY;       // +0x38
};

// a copy of a context for the duration of one item (0x68 bytes)
struct cHtmlSubCtx : public cHtmlCtx
{
	cHtmlSubCtx(cHtmlCtx *parent);   // 0x00909ECD
	~cHtmlSubCtx();                  // 0x008FB68A
	uint8_t rest[0x68 - sizeof(cHtmlCtx)];
};

class cHtmlItem
{
public:
	virtual ~cHtmlItem() {}
	virtual void Slot1(cHtmlItem *child) {}
	virtual bool Slot2() { return false; }
	virtual void Slot3(cHtmlCtx *ctx) {}
	virtual void Slot4() {}
	virtual void Slot5(cHtmlCtx *ctx) {}
	virtual bool IsLeaf() { return false; }
	virtual int HitTest(cHtmlItem **hit, int x, int y);
	virtual void Slot8(int) {}
	virtual void Slot9(int) {}
	virtual void Slot10(int arg) {}

	void Merge(const cRZRect *r);   // 0x009084A0
public:
	int id;
	bool flag8;
	bool flag9;
	cRZRect area;
};

class cHtmlContainer : public cHtmlItem
{
public:
	cHtmlContainer(int itemId);
	virtual ~cHtmlContainer();
	virtual void Slot1(cHtmlItem *child);
	virtual bool Slot2() { return true; }
	virtual void Slot3(cHtmlCtx *ctx);
	virtual void Slot4();
	virtual void Slot5(cHtmlCtx *ctx);
	virtual void Slot10(int arg);
protected:
	std::vector<cHtmlItem *> children;   // +0x1C
};

// a table cell (the item class with id 0x10)
class cHtmlItem10 : public cHtmlContainer
{
public:
	cHtmlItem10();
	virtual void Slot3(cHtmlCtx *ctx);
	virtual void Slot4();
	virtual void Slot5(cHtmlCtx *ctx);

	void LayoutAt(cHtmlCtx *ctx, const cRZRect *r);   // 0x00909837
public:
	void *ptr28;
	int count2C;
	unsigned minWidth;     // +0x30
	unsigned handle;       // +0x34
	bool flag38;
	bool flag39;
};

// a column: minimum and maximum width, widths and positions
struct sHtmlCol
{
	int minW;      // +0x00
	int maxW;      // +0x04
	int lo;        // +0x08
	int hi;        // +0x0C
	int width;     // +0x10
	int pos;       // +0x14
	int slack;     // +0x18
};

// the table (the item class with id 0x0E)
class cHtmlTable : public cHtmlContainer
{
public:
	void MaxHeight(int row, int h);      // 0x009097D9
	void MinWidth(int col, int w);       // 0x00909A47
	void MaxWidth(int col, int w);       // 0x00909A6D
	void FixedWidth(int col, int w);     // 0x00909A93
public:
	uint8_t pad_0x28[0x70 - 0x28];
	std::vector<sHtmlCol> cols;      // +0x70
	std::vector<int> heights;        // +0x7C
	std::vector<int> tops;           // +0x88
};

class cHtmlRow : public cHtmlContainer
{
public:
	void Layout(cHtmlCtx *ctx, cHtmlTable *table, int row, bool place, bool fixed);   // 0x00909FF2
protected:
	std::vector<cHtmlItem10 *> cells;   // +0x28  TODO(layout)
};



// The three width and height updates are visible to the caller: Layout keeps the
// cell's area pointer in edx across the calls of MaxHeight.
#pragma code_seg(".text$009097D9")
void cHtmlTable::MaxHeight(int row, int h)   // 0x009097D9 (integrated copy: HtmlItems1.cpp)
{
	heights[row] = std::max(heights[row], h);
}

#pragma code_seg(".text$00909A47")
void cHtmlTable::MinWidth(int col, int w)   // 0x00909A47 (integrated copy: HtmlItems1.cpp)
{
	sHtmlCol &column = cols[col];
	if (column.minW < w)
		column.minW = w;
	column.maxW = std::max(column.maxW, column.minW);
}

#pragma code_seg(".text$00909A6D")
void cHtmlTable::MaxWidth(int col, int w)   // 0x00909A6D (integrated copy: HtmlItems1.cpp)
{
	sHtmlCol &column = cols[col];
	if (column.maxW < w)
		column.maxW = w;
	column.maxW = std::max(column.maxW, column.minW);
}

#pragma code_seg(".text$00909FF2")
void cHtmlRow::Layout(cHtmlCtx *ctx, cHtmlTable *table, int row, bool place, bool fixed)
{
	if (!place)
	{
		int col = 0;
		for (std::vector<cHtmlItem10 *>::iterator it = cells.begin(), end = cells.end(); it != end; ++it)
		{
			cHtmlItem10 *cell = *it;
			cHtmlSubCtx sub(ctx);
			if (cell->count2C == 0)
			{
				int left = ctx->originX - ctx->scrollX;
				int w = cell->minWidth;
				table->FixedWidth(col, w);
				sub.Op515(left, 0x3FFFFFFF);
				sub.Op54E(w + left, 0x3FFFFFFF);
				sub.cursorX = left;
			}
			cell->Slot3(&sub);
			table->MaxHeight(row, cell->area.bottom - cell->area.top);
			table->MaxWidth(col, cell->area.right - cell->area.left);
			if (cell->count2C == 0)
				table->MinWidth(col, cell->area.right - cell->area.left);
			col++;
		}
	}
	else
	{
		int col = 0;
		std::vector<cHtmlItem10 *>::iterator it = cells.begin();
		std::vector<cHtmlItem10 *>::iterator end = cells.end();
		int dx = ctx->originX - ctx->scrollX;
		int top = table->tops[row] - ctx->scrollY + ctx->originY;
		int bottom = table->tops[row + 1] - ctx->scrollY + ctx->originY;
		flag8 = false;
		for (; it != end; ++it)
		{
			cHtmlItem10 *cell = *it;
			int left = table->cols[col].pos + dx;
			int right = table->cols[col + 1].pos + dx;
			cHtmlSubCtx sub(ctx);
			sub.Op515(left, 0x3FFFFFFF);
			sub.Op54E(right, 0x3FFFFFFF);
			sub.cursorX = left;
			sub.cursorY = top;
			if (fixed)
			{
				cRZRect r(left, top, right, bottom);
				cell->LayoutAt(&sub, &r);
			}
			else
				cell->Slot3(&sub);
			const cRZRect &area = cell->area;
			table->MaxHeight(row, area.bottom - area.top);
			int w = area.right - area.left;
			if (w > right - left)
				table->MinWidth(col, w);
			Merge(&area);
			col++;
		}
		flag9 = true;
	}
}
#pragma code_seg()
// needs-merge-with: src/o1/cHtmlThing/HtmlItems1.cpp
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 00909FF2
// needs-merge-with: src/o1/cHtmlThing/HtmlItems1.cpp
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/cHtmlThing/HtmlItems1.cpp
// merge-vas: 00909FF2

// Small accessors and helpers of the in-game browser (cHtmlParserView / cHtmlItem family)
// in 0x900000-0x90A000. Class and member names are inferred; offsets are exact.
#include <string>
#define FLD(T, off) (*(T *)((char *)this + (off)))
class cRZString
{
public:
	char pad_0xad0[4];
	std::string str;
	char pad_0xad1[0x14 - 4 - sizeof(std::string)];
	cRZString *Assign(const cRZString &other);   // 0x00424380
};
class cIGZUnknownLike_009006B4
{
public:
	virtual bool QueryInterface(unsigned id, void **out);
	virtual unsigned AddRef();
	virtual unsigned Release();
};
void RectUnion_009006B4(cRZRect *dst, const cRZRect *src);   // 0x005DC980 (cdecl)
void Fn90A9EE_009006B4(int a, void *b);   // 0x0090A9EE (cdecl)
extern int gHtml62490, gHtml62498, gHtml6249c_009006B4;
class cHtmlCtx_009006B4
{
public:
	void Op8FE19F();   // 0x008FE19F
};
class cHtmlThing_009006B4
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
	virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
	virtual int v8();

	void *GetAt180();                                  // 0x009006B4
	int Forward8();                                    // 0x009006BB
	void SetByte29(char c);                            // 0x009006C0
	static int GetG9c();                               // 0x009006CA
	static int GetG98();                               // 0x009006D0
	char GetByte2A();                                  // 0x009006D6
	void Get40(cRZString *out, int *outInt);           // 0x009006F2
	void Get58(cRZString *out, int *outInt);           // 0x0090070F
	bool GetB8(cRZString *out);                        // 0x009007A1
	bool SetPtr14(cIGZUnknownLike_009006B4 *p);                 // 0x009081BB
	void Calc(int *a, int *b);                         // 0x009082CA
	void Call2C(int a);                                // 0x009083C5
	bool Check(unsigned idx, unsigned *out, bool b);   // 0x00908FA5
	void Max7C(int idx, int v);                        // 0x009097D9
	void Ext70A(int idx, int v);                       // 0x00909A47
	void Ext70B(int idx, int v);                       // 0x00909A6D
};
#pragma code_seg(".text$009006B4")
void *cHtmlThing_009006B4::GetAt180()
{
	return (char *)this + 0x180;
}
#pragma code_seg(".text$009006BB")
int cHtmlThing_009006B4::Forward8()
{
	return v8();
}
#pragma code_seg(".text$009006C0")
void cHtmlThing_009006B4::SetByte29(char c)
{
	FLD(char, 0x29) = c;
}
#pragma code_seg(".text$009006CA")
int cHtmlThing_009006B4::GetG9c()
{
	return gHtml6249c_009006B4;
}
#pragma code_seg(".text$009006D0")
int cHtmlThing_009006B4::GetG98()
{
	return gHtml62498;
}
#pragma code_seg(".text$009006D6")
char cHtmlThing_009006B4::GetByte2A()
{
	return FLD(char, 0x2a);
}
#pragma code_seg(".text$009006F2")
void cHtmlThing_009006B4::Get40(cRZString *out, int *outInt)
{
	out->Assign(FLD(cRZString, 0x40));
	*outInt = FLD(int, 0x54);
}
#pragma code_seg(".text$0090070F")
void cHtmlThing_009006B4::Get58(cRZString *out, int *outInt)
{
	out->Assign(FLD(cRZString, 0x58));
	*outInt = FLD(int, 0x6c);
}
#pragma code_seg(".text$009007A1")
bool cHtmlThing_009006B4::GetB8(cRZString *out)
{
	if (FLD(cRZString *, 0xb8))
	{
		out->Assign(*FLD(cRZString *, 0xb8));
		return true;
	}
	out->str.erase();
	return false;
}
#pragma code_seg(".text$009081BB")
bool cHtmlThing_009006B4::SetPtr14(cIGZUnknownLike_009006B4 *p)
{
	FLD(cIGZUnknownLike_009006B4 *, 0x14) = p;
	if (p)
		p->AddRef();
	return false;
}
#pragma code_seg(".text$009082CA")
void cHtmlThing_009006B4::Calc(int *a, int *b)
{
	*b = FLD(int, 0x14);
	switch (FLD(int, 0x18))
	{
	case 2:
		*a = 0;
		break;
	case 3:
		*a = FLD(unsigned, 0x14) >> 1;
		break;
	case 4:
		*a = FLD(int, 0x14);
		break;
	default:
		*a = FLD(int, 0x14);
		break;
	}
}
#pragma code_seg(".text$009083C5")
void cHtmlThing_009006B4::Call2C(int a)
{
	Fn90A9EE_009006B4(a, (char *)this + 0x2c);
}
#pragma code_seg(".text$00908FA5")
bool cHtmlThing_009006B4::Check(unsigned idx, unsigned *out, bool b)
{
	unsigned n = FLD(unsigned, 0x10);
	if (idx < n && !b)
	{
		*out = 0;
		return true;
	}
	*out = n;
	return FLD(unsigned, 0x10) == idx;
}
#pragma code_seg()
