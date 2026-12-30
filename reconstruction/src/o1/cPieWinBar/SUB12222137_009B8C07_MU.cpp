// flags: o1
#include <algorithm>
#include <vector>
#include "cGZGraph.h"

class cIGZFont : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0;
	virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0;
	virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0;
	virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; virtual void U30() = 0;
	virtual void U31() = 0; virtual void U32() = 0; virtual void U33() = 0; virtual void U34() = 0;
	virtual void U35() = 0; virtual void U36() = 0;
	virtual int32_t GetHeight(int32_t a, int32_t b) = 0;   // 37
	virtual void U38() = 0; virtual void U39() = 0; virtual void U40() = 0; virtual void U41() = 0;
	virtual void U42() = 0; virtual void U43() = 0; virtual void U44() = 0; virtual void U45() = 0;
	virtual void U46() = 0; virtual void U47() = 0;
	virtual int32_t GetWidth(const char *text, int32_t length) = 0;   // 48
	virtual void U49() = 0; virtual void U50() = 0; virtual void U51() = 0;
	virtual void DrawText(cIGZBuffer *c, cRZRect *r, const char *text, int32_t length, int32_t a,
		int32_t color, int32_t backColor, int32_t d, int32_t e) = 0;   // 52
};

struct cElemB
{
	uint8_t b0;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemB();   // 0x009B74CE
	cElemB &operator=(const cElemB &o);   // 0x009B978D
};

// ---- 0x00ADE648
class cIGZBarGraph
{
public:
	cIGZBarGraph() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0; virtual void C22() = 0;
	virtual void C23() = 0; virtual int32_t C24(uint32_t a, uint32_t b) = 0; virtual void C25() = 0; virtual void C26() = 0;
	virtual void C27() = 0; virtual void C28(uint32_t i, cRZRect *r) = 0;
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize) = 0;   // 29
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 30
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 31
	virtual void C32() = 0; virtual void C33() = 0;
	virtual float GetHighestAxisValue(int32_t axis) = 0;   // 34
	virtual float GetLowestAxisValue(int32_t axis) = 0;   // 35
	virtual void C36() = 0; virtual int32_t C37() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // 38
	virtual cIGZGraph *AsIGZGraph() = 0;   // 39
};

class cGZBarGraph : public cGZGraph, public cIGZBarGraph
{
public:
	cGZBarGraph();
	virtual ~cGZBarGraph();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void DrawTicks(cIGZBuffer *buffer, int32_t axes);
	virtual void DrawTickText(cIGZBuffer *buffer, int32_t axes);
	virtual void DrawGraphData(cIGZBuffer *buffer);
	virtual float GetHighestAxisValue(int32_t axis);
	virtual float GetLowestAxisValue(int32_t axis);
	virtual void CompleteRedraw(cIGZBuffer *buffer);
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize);
	virtual cIGZWin *AsIGZWin();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21(); virtual void C22();
	virtual void C23(); virtual int32_t C24(uint32_t a, uint32_t b); virtual void C25(); virtual void C26();
	virtual void C27(); virtual void C28(uint32_t i, cRZRect *r);
	virtual void C32(); virtual void C33();
	virtual void C36(); virtual int32_t C37();
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;
	int32_t orientation;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	std::vector<cRZString> categoryNames;   // +0x250
	float f25c, f260, f264;
};

#pragma code_seg(".text$009B8C07")
void cGZBarGraph::DrawTickText(cIGZBuffer *buffer, int32_t axes)
{
	// (shared by both arms: each has the same slot in the two of them)
	int32_t color, height, margin;
	uint32_t i, count;
	if (orientation == 0)
	{
		if ((axes & 2) && tickText[1])
			cGZGraph::DrawTickText(buffer, 2);
		if ((axes & 1) && tickText[0] && rows.size() != 0)
		{
			cIGZFont *font = tickFonts[0];
			if (font)
			{
				color = tickTextColors[0];
				height = font->GetHeight(0, 0);
				margin = GetMaxTickLengthForAxis(0);
				for (i = 0, count = std::min(rows[0].size(), categoryNames.size()); i < count; ++i)
				{
					const cRZString &label = categoryNames[i];
					if (label.size())
					{
						cRZRect rect;
						C28(i, &rect);
						int32_t width = font->GetWidth(label.c_str(), label.size());
						rect.top = graphArea.bottom + margin;
						rect.bottom = rect.top + height;
						rect.left = rect.left + ((rect.right - rect.left) / 2 - width / 2) - 1;
						rect.right = width + rect.left + 2;
						if (color == 0x80000000)
							font->DrawText(buffer, &rect, label.c_str(), label.size(), 1, 0x8000000, 0x8000000, 0, 0);
						else
							font->DrawText(buffer, &rect, label.c_str(), label.size(), 1, color, 0x8000000, 0, 0);
					}
				}
			}
		}
	}
	else if (orientation == 1)
	{
		if ((axes & 1) && tickText[0])
			cGZGraph::DrawTickText(buffer, 1);
		if ((axes & 2) && tickText[1] && rows.size() != 0)
		{
			cIGZFont *font = tickFonts[1];
			if (font)
			{
				color = tickTextColors[1];
				height = font->GetHeight(0, 0);
				margin = GetMaxTickLengthForAxis(1);
				for (i = 0, count = std::min(rows[0].size(), categoryNames.size()); i < count; ++i)
				{
					const cRZString &label = categoryNames[i];
					if (!label.empty())
					{
						cRZRect rect;
						C28(i, &rect);
						int32_t width = font->GetWidth(label.c_str(), label.size());
						rect.right = graphArea.left - margin;
						rect.left = rect.right - width;
						rect.top += (rect.bottom - rect.top) / 2 - height / 2;
						rect.bottom = rect.top + height + 1;
						if (color == 0x80000000)
							font->DrawText(buffer, &rect, label.c_str(), label.size(), 1, 0x8000000, 0x8000000, 0, 0);
						else
							font->DrawText(buffer, &rect, label.c_str(), label.size(), 1, color, 0x8000000, 0, 0);
					}
				}
			}
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
