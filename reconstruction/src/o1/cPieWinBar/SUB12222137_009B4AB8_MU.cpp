// flags: o1
#include <vector>
#include "cGZGraph.h"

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

// The classes derived from cGZGraph add an abstract interface at +0x22C: its own QueryInterface, AddRef and Release,
// methods of its own, and some that repeat the virtuals of cGZGraph.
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
	virtual void C23() = 0; virtual int32_t GetLeftOfBar(uint32_t a, uint32_t b) = 0; virtual void C25() = 0; virtual void C26() = 0;
	virtual void C27() = 0; virtual void GetRectOfBarsInCategory() = 0;
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize) = 0;   // 29
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 30
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 31
	virtual void C32() = 0; virtual void C33() = 0;
	virtual float GetHighestAxisValue(int32_t axis) = 0;   // 34
	virtual float GetLowestAxisValue(int32_t axis) = 0;   // 35
	virtual void CalculateBarWidthAndSpacing() = 0; virtual int32_t CalculateMaximumBarWidth() = 0;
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
	virtual void C23(); virtual int32_t GetLeftOfBar(uint32_t group, uint32_t bar); virtual void C25(); virtual void C26();
	virtual void C27(); virtual void GetRectOfBarsInCategory();
	virtual void C32(); virtual void C33();
	virtual void CalculateBarWidthAndSpacing(); virtual int32_t CalculateMaximumBarWidth();
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;
	int32_t orientation;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	std::vector<cRZString> categoryNames;   // +0x250, ~vector is 0x00419140
	float f25c, f260, f264;
};

// (the pixel position of a bar: the gaps before its group, the bars of earlier groups in mode 1, the bar
// itself, then the plot's left or top edge; the class tables call it cGZBarGraph::GetLeftOfBar)
#pragma code_seg(".text$009B4AB8")
int32_t cGZBarGraph::GetLeftOfBar(uint32_t group, uint32_t bar)
{
	if (!rows.empty())
	{
		if (mode == 0)
		{
			if (orientation == 0)
			{
				float position = (group + 1) * f260;
				position += group * f25c;
				position += graphArea.left;
				return (int32_t)position;
			}
			else
			{
				float position = (group + 1) * f260;
				position += group * f25c;
				position += graphArea.top;
				return (int32_t)position;
			}
		}
		else if (mode == 1)
		{
			if (orientation == 0)
			{
				float position = (group + 1) * f260;
				position += (float)rows.size() * group * f25c;
				position += bar * f25c;
				position += graphArea.left;
				return (int32_t)position;
			}
			else
			{
				float position = (group + 1) * f260;
				position += (float)rows.size() * group * f25c;
				position += bar * f25c;
				position += graphArea.top;
				return (int32_t)position;
			}
		}
	}
	return (int32_t)f260;
}
#pragma code_seg()
