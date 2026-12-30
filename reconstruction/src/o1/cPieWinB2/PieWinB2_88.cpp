// flags: o1
#include <vector>
#include "cGZGraph.h"

struct cPiePt { float x, y; };
typedef std::vector<cPiePt> cPieRow;

struct cElemC
{
	uint8_t b0;
	int32_t i4;
	int32_t i8;
	cRZString s;   // +0xC
	uint8_t b20;
	cElemC();   // 0x009B74F0
	cElemC &operator=(const cElemC &o);   // 0x009B97C6
};

// ---- 0x00ADEA90
class cIGZScatterGraph
{
public:
	cIGZScatterGraph() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void C3() = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
	virtual void C7() = 0; virtual void C8() = 0; virtual void C9() = 0; virtual void C10() = 0;
	virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0; virtual void C14() = 0;
	virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0; virtual void C18() = 0;
	virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void GetAutomaticGraphAreaRect(cRZRect &area) = 0;   // 22
	virtual void GetAutomaticAxisMinValue(int32_t axis, float &value) = 0;   // 23
	virtual void GetAutomaticAxisMaxValue(int32_t axis, float &value) = 0;   // 24
	virtual float GetHighestAxisValue(int32_t axis) = 0;   // 25
	virtual float GetLowestAxisValue(int32_t axis) = 0;   // 26
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 27
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 28
	virtual void LoadDefaultFonts() = 0;   // 29
	virtual void C30(cIGZBuffer *c, int32_t *pt, int32_t row) = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // 31
	virtual cIGZGraph *AsIGZGraph() = 0;   // 32
};

class cGZScatterGraph : public cGZGraph, public cIGZScatterGraph
{
public:
	cGZScatterGraph();
	virtual ~cGZScatterGraph();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();   // 0x009B625F
	virtual void LoadDefaultFonts();
	virtual void DrawGraphData(cIGZBuffer *buffer);
	virtual float GetHighestAxisValue(int32_t axis);
	virtual float GetLowestAxisValue(int32_t axis);
	virtual void GetAutomaticGraphAreaRect(cRZRect &area);
	virtual void GetAutomaticAxisMinValue(int32_t axis, float &value);
	virtual void GetAutomaticAxisMaxValue(int32_t axis, float &value);
	virtual void CompleteRedraw(cIGZBuffer *buffer);
	virtual cIGZWin *AsIGZWin();
	virtual void C3(); virtual void C4(); virtual void C5(); virtual void C6();
	virtual void C7(); virtual void C8(); virtual void C9(); virtual void C10();
	virtual void C11(); virtual void C12(); virtual void C13(); virtual void C14();
	virtual void C15(); virtual void C16(); virtual void C17(); virtual void C18();
	virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C30(cIGZBuffer *c, int32_t *pt, int32_t row);
	virtual cIGZGraph *AsIGZGraph();
	uint8_t flag230;
	std::vector<cPieRow> rows;   // +0x234, ~vector is 0x009965EE
	std::vector<cElemC> elems;   // +0x240
	cIGZFont *symbolFont;   // +0x24C
	int32_t i250;
};

#pragma code_seg(".text$009B92E4")
void cGZScatterGraph::GetAutomaticGraphAreaRect(cRZRect &area)
{
	cRZRect r;
	cGZGraph::GetAutomaticGraphAreaRect(r);
	if (r.Height() < r.Width())
		r.right = r.left + r.Height();
	else if (r.Height() > r.Width())
		r.bottom = r.top + r.Width();
	area = r;
}
#pragma code_seg()
