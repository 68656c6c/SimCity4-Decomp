// flags: o1
#include <vector>
#include "cGZGraph.h"
#include "cIGZBuffer.h"

struct cElemA
{
	uint8_t b0, b1;
	int32_t i4;
	uint8_t b8;
	int32_t iC;
	int32_t i10;
	cRZString s;   // +0x14
	cElemA &operator=(const cElemA &o);   // 0x009B974E
};

// The classes derived from cGZGraph add an abstract interface at +0x22C: its own QueryInterface, AddRef and Release,
// methods of its own, and some that repeat the virtuals of cGZGraph.
// ---- 0x00ADF2E8 (its thunks and the later slots live in game code at 0x0076B6xx)
class cIGZLineGraph
{
public:
	cIGZLineGraph() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0;
	virtual void C4(cIGZUnknown *o, int32_t v) = 0;
	virtual void C5() = 0;
	virtual void C6() = 0;
	virtual void C7() = 0;
	virtual void C8() = 0;
	virtual void C9() = 0;
	virtual void C10() = 0;
	virtual void C11() = 0;
	virtual void C12() = 0;
	virtual void C13() = 0;
	virtual void C14() = 0;
	virtual void C15() = 0;
	virtual void C16() = 0;
	virtual void C17() = 0;
	virtual void C18() = 0;
	virtual void C19() = 0;
	virtual void C20() = 0;
	virtual void C21() = 0;
	virtual void C22() = 0;
	virtual void C23() = 0;
	virtual void C24() = 0;
	virtual float GetHighestAxisValue(int32_t axis) = 0;   // 25
	virtual float GetLowestAxisValue(int32_t axis) = 0;   // 26
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 27
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 28
	virtual void LoadDefaultFonts() = 0;   // 29
	virtual int32_t GetCenterOfDataPoint(int32_t i) = 0; virtual void DrawSymbol() = 0; virtual void DrawLine() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // 33
	virtual cIGZGraph *AsIGZGraph() = 0;   // 34
};

class cGZLineGraph : public cGZGraph, public cIGZLineGraph
{
public:
	cGZLineGraph();
	virtual ~cGZLineGraph();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();   // 0x009B5E8B
	virtual void LoadDefaultFonts();
	virtual void DrawTicks(cIGZBuffer *buffer, int32_t axes);
	virtual void DrawTickText(cIGZBuffer *buffer, int32_t axes);
	virtual void DrawGraphData(cIGZBuffer *buffer);
	virtual float GetHighestAxisValue(int32_t axis);
	virtual float GetLowestAxisValue(int32_t axis);
	virtual void CompleteRedraw(cIGZBuffer *buffer);
	virtual bool DrawLine(cIGZBuffer *buffer, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color, uint32_t width);
	virtual void C3();
	virtual void C4(cIGZUnknown *o, int32_t v);
	virtual void C5();
	virtual void C6();
	virtual void C7();
	virtual void C8();
	virtual void C9();
	virtual void C10();
	virtual void C11();
	virtual void C12();
	virtual void C13();
	virtual void C14();
	virtual void C15();
	virtual void C16();
	virtual void C17();
	virtual void C18();
	virtual void C19();
	virtual void C20();
	virtual void C21();
	virtual void C22();
	virtual void C23();
	virtual void C24();
	virtual int32_t GetCenterOfDataPoint(int32_t i); virtual void DrawSymbol(); virtual void DrawLine();
	virtual cIGZWin *AsIGZWin() { return this; }
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA> elems;   // +0x240
	std::vector<cRZString> categoryNames;   // +0x24C, ~vector is 0x00419140
	cIGZFont *symbolFont;   // +0x258
	int32_t i25c;
};

#pragma code_seg(".text$009B45CE")
void cGZLineGraph::DrawTicks(cIGZBuffer *buffer, int32_t axes)
{
	if (mode == 0 && (axes & 2))
		cGZGraph::DrawTicks(buffer, 2);
	if (mode == 1 && (axes & 1))
		cGZGraph::DrawTicks(buffer, 1);

	if (!majorTicks[0] && !minorTicks[0] && !majorTicks[1] && !minorTicks[1])
		return;
	if (rows.size() == 0)
		return;
	if (!buffer->Lock(0x8004))
		return;

	cRZRect majorLine, minorLine;
	int32_t position;   // the second loop still reads the value the first one left here, as the original does
	uint32_t count, i;   // one i for both loops: the original keeps it in one stack slot
	if (mode == 0 && (axes & 1) && (majorTicks[0] || minorTicks[0]))
	{
		if (majorTicks[0])
		{
			majorLine.bottom = graphArea.bottom + majorTickLength[0];
			majorLine.top = majorTickGrid[0] ? graphArea.top : graphArea.bottom;
		}
		if (minorTicks[0])
		{
			minorLine.bottom = graphArea.bottom + minorTickLength[0];
			minorLine.top = minorTickGrid[0] ? graphArea.top : graphArea.bottom;
		}
		for (i = 0, count = rows[0].size(); i < count; i++)
		{
			position = GetCenterOfDataPoint(i);
			if (minorTicks[0])
			{
				if (i == 0)
					minorLine.left = minorLine.right = graphArea.left;
				else if (i == count - 1)
					minorLine.left = minorLine.right = graphArea.right;
				else
					minorLine.left = minorLine.right = position;
				DrawLine(buffer, minorLine.left, minorLine.top, minorLine.right, minorLine.bottom, tickColor, 1);
			}
			if (majorTicks[0] && i + 1 < count)
			{
				majorLine.left = majorLine.right = (GetCenterOfDataPoint(i + 1) + position) / 2;
				DrawLine(buffer, majorLine.left, majorLine.top, majorLine.right, majorLine.bottom, tickColor, 1);
			}
		}
	}
	if (mode == 1 && (axes & 2) && (majorTicks[1] || minorTicks[1]))
	{
		if (majorTicks[1])
		{
			majorLine.left = graphArea.left - majorTickLength[1];
			majorLine.right = majorTickGrid[1] ? graphArea.right : graphArea.left;
		}
		if (minorTicks[1])
		{
			minorLine.left = graphArea.left - minorTickLength[1];
			minorLine.right = minorTickGrid[1] ? graphArea.right : graphArea.left;
		}
		for (i = 0, count = rows[0].size(); i < count; i++)
		{
			int32_t y = GetCenterOfDataPoint(i);
			if (minorTicks[1])
			{
				if (i == 0)
					minorLine.top = minorLine.bottom = graphArea.top;
				else if (i == count - 1)
					minorLine.top = minorLine.bottom = graphArea.bottom;
				else
					minorLine.top = minorLine.bottom = y;
				DrawLine(buffer, minorLine.left, minorLine.top, minorLine.right, minorLine.bottom, tickColor, 1);
			}
			if (majorTicks[1] && i + 1 < count)
			{
				majorLine.top = majorLine.bottom = (GetCenterOfDataPoint(i + 1) + position) / 2;
				DrawLine(buffer, majorLine.left, majorLine.top, majorLine.right, majorLine.bottom, tickColor, 1);
			}
		}
	}
	buffer->Unlock(0x8004);
}
#pragma code_seg()
