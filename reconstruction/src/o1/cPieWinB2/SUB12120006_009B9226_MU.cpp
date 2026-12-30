// flags: o1
// LoadDefaultFonts of the scatter graph and the pie graph: load a 12-point font by name with a fallback ("windings" then
// "dingbats"; "arial" then "helvetica"), set it through the interface at +0x22C, then call the base class.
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

struct cElemD
{
	int32_t i0, i4;
	cRZString s;   // +8
	cElemD();   // 0x009B750D
	cElemD &operator=(const cElemD &o);   // 0x009B97FB
};

class cIGZFont : public cIGZUnknown {};   // nothing of its own is used here

// ---- 0x00ADEA90
class cIGZScatterGraph
{
public:
	cIGZScatterGraph() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetSymbolFont(cIGZFont *font, uint32_t color) = 0; virtual void C4() = 0; virtual void C5() = 0; virtual void C6() = 0;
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
	virtual void SetSymbolFont(cIGZFont *font, uint32_t color); virtual void C4(); virtual void C5(); virtual void C6();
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

// ---- 0x00ADEEC0
class cIGZPieGraph
{
public:
	cIGZPieGraph() {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;   // 3
	virtual bool Shutdown() = 0;   // 4
	virtual void C5() = 0; virtual void C6() = 0; virtual void C7() = 0; virtual void C8() = 0;
	virtual void C9() = 0; virtual void C10() = 0;
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 11
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 12
	virtual void SetGraphArea(const cRZRect &area) = 0;   // 13
	virtual void C14() = 0; virtual void SetPercentageTextFont(cIGZFont *font, uint32_t color) = 0; virtual void C16() = 0; virtual void C17() = 0;
	virtual void C18() = 0; virtual void C19() = 0; virtual void C20() = 0; virtual void C21() = 0;
	virtual void C22() = 0; virtual void C23() = 0; virtual void C24() = 0; virtual void C25() = 0;
	virtual void C26() = 0; virtual void C27() = 0; virtual void C28() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // 29
	virtual cIGZGraph *AsIGZGraph() = 0;   // 30
};

class cGZPieGraph : public cGZGraph, public cIGZPieGraph
{
public:
	cGZPieGraph();
	virtual ~cGZPieGraph();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void LoadDefaultFonts();
	virtual void DrawGraphData(cIGZBuffer *buffer);
	virtual void SetGraphArea(const cRZRect &area);
	virtual void CompleteRedraw(cIGZBuffer *buffer);
	virtual cIGZWin *AsIGZWin();
	virtual void C5(); virtual void C6(); virtual void C7(); virtual void C8();
	virtual void C9(); virtual void C10();
	virtual void C14(); virtual void SetPercentageTextFont(cIGZFont *font, uint32_t color); virtual void C16(); virtual void C17();
	virtual void C18(); virtual void C19(); virtual void C20(); virtual void C21();
	virtual void C22(); virtual void C23(); virtual void C24(); virtual void C25();
	virtual void C26(); virtual void C27(); virtual void C28();
	virtual cIGZGraph *AsIGZGraph();
	int32_t i230;
	bool b234;
	std::vector<int32_t> v238;
	int32_t i244;
	std::vector<cElemD> elems;   // +0x248
	float f254;
	cIGZFont *percentageTextFont;   // +0x258
	int32_t i25c;
	int32_t i260, i264;
	cRZRect r268;
	cRZRect z278;
	int32_t i288;
};

// (the font service: slot 11 loads a font by name)
class cIGZPieFontSvc : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual cIGZFont *Load(const cRZString &name, int32_t a, int32_t size, int32_t b, int32_t c) = 0;   // 11
};
cIGZPieFontSvc *RZGetPieFontSvc();   // 0x00913D22

#pragma code_seg(".text$009B9226")
void cGZScatterGraph::LoadDefaultFonts()
{
	if (symbolFont == 0)
	{
		cIGZPieFontSvc *svc = RZGetPieFontSvc();
		if (svc)
		{
			cIGZFont *f = svc->Load(cRZString("windings"), 0, 12, 0, 1);
			if (!f)
				f = svc->Load(cRZString("dingbats"), 0, 12, 0, 1);
			if (f)
			{
				SetSymbolFont(f, 0x80000000);
				f->Release();
			}
		}
	}
	cGZGraph::LoadDefaultFonts();
}
#pragma code_seg()

#pragma code_seg(".text$009B946F")
void cGZPieGraph::LoadDefaultFonts()
{
	if (percentageTextFont == 0)
	{
		cIGZPieFontSvc *svc = RZGetPieFontSvc();
		if (svc)
		{
			cIGZFont *f = svc->Load(cRZString("arial"), 0, 12, 0, 1);
			if (!f)
				f = svc->Load(cRZString("helvetica"), 0, 12, 0, 1);
			if (f)
			{
				SetPercentageTextFont(f, 0x80000000);
				f->Release();
			}
		}
	}
	cGZGraph::LoadDefaultFonts();
}
#pragma code_seg()
// submitted: noratheexplora; model claude
