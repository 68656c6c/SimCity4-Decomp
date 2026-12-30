// flags: o1
// LoadDefaultFonts of the line graph: load a 12-point font by name with a fallback ("windings" then "dingbats"), set it through
// the interface at +0x22C, then call the base class.
#include <vector>
#include "cGZGraph.h"

class cIGZFont : public cIGZUnknown {};   // nothing of its own is used here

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
	virtual void SetSymbolFont(cIGZFont *font, uint32_t color) = 0;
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
	virtual int32_t C30(int32_t i) = 0; virtual void C31() = 0; virtual void C32() = 0;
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
	virtual void SetSymbolFont(cIGZFont *font, uint32_t color);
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
	virtual int32_t C30(int32_t i); virtual void C31(); virtual void C32();
	virtual cIGZWin *AsIGZWin() { return this; }
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA> elems;   // +0x240
	std::vector<cRZString> categoryNames;   // +0x24C, ~vector is 0x00419140
	cIGZFont *symbolFont;   // +0x258
	int32_t i25c;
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

#pragma code_seg(".text$009B8210")
void cGZLineGraph::LoadDefaultFonts()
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
// submitted: noratheexplora
