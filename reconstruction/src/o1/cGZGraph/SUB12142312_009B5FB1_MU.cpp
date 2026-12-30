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
	virtual int32_t C30(int32_t i) = 0; virtual void C31(cIGZBuffer *c, int32_t *pts, int32_t i) = 0; virtual void C32(cIGZBuffer *c, int32_t *pts, int32_t i) = 0;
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
	virtual int32_t C30(int32_t i); virtual void C31(cIGZBuffer *c, int32_t *pts, int32_t i); virtual void C32(cIGZBuffer *c, int32_t *pts, int32_t i);
	virtual cIGZWin *AsIGZWin() { return this; }
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;   // +0x230
	std::vector<std::vector<float> > rows;   // +0x234
	std::vector<cElemA> elems;   // +0x240
	std::vector<cRZString> categoryNames;   // +0x24C, ~vector is 0x00419140
	cIGZFont *symbolFont;   // +0x258
	int32_t i25c;
};

#pragma code_seg()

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
	virtual void U35() = 0; virtual void U36() = 0; virtual void U37() = 0; virtual void U38() = 0;
	virtual void U39() = 0; virtual void U40() = 0; virtual void U41() = 0; virtual void U42() = 0;
	virtual void U43() = 0; virtual void U44() = 0; virtual void U45() = 0; virtual void U46() = 0;
	virtual void U47() = 0; virtual void U48() = 0; virtual void U49() = 0; virtual void U50() = 0;
	virtual void U51() = 0; virtual void U52() = 0; virtual void U53() = 0; virtual void U54() = 0;
	virtual bool LockSurfaceForFontUse(void *surface) = 0;   // 55
	virtual bool UnlockSurfaceForFontUse(void *surface) = 0;     // 56
};

#pragma code_seg(".text$009B5FB1")
void cGZLineGraph::DrawGraphData(cIGZBuffer *buffer)
{
	int32_t count = rows.size();
	if (count == 0)
		return;
	uint32_t n = rows[0].size();
	if (n == 0)
		return;
	int32_t vertical = mode == 0;
	int32_t i, j;
	int32_t line[4];
	int32_t pt[2];
	if (buffer->Lock(0x8004))
	{
		for (i = 0; i < count; i++)
		{
			if (elems[i].b8)
			{
				std::vector<float> &row = rows[i];
				n = row.size();
				for (j = 0; j < (int32_t)(n - 1); j++)
				{
					float a = row[j];
					float b = row[j + 1];
					line[0] = C30(j);
					line[1] = ValueToPixel(vertical, a, 1);
					line[2] = C30(j + 1);
					line[3] = ValueToPixel(vertical, b, 1);
					if (mode == 1)
					{
						int32_t t = line[0];
						line[0] = line[3];
						line[3] = line[2];
						line[2] = line[1];
						line[1] = t;
					}
					C32(buffer, line, i);
				}
			}
		}
		buffer->Unlock(0x8004);
	}
	if (symbolFont && symbolFont->LockSurfaceForFontUse(buffer))
	{
		for (i = 0; i < count; i++)
		{
			if (elems[i].b0)
			{
				std::vector<float> &row = rows[i];
				for (j = 0; j < (int32_t)n; j++)
				{
					float a = row[j];
					pt[0] = C30(j);
					pt[1] = ValueToPixel(vertical, a, 1);
					if (mode == 1)
					{
						int32_t t = pt[0];
						pt[0] = pt[1];
						pt[1] = t;
					}
					C31(buffer, pt, i);
				}
			}
		}
		symbolFont->UnlockSurfaceForFontUse(buffer);
	}
}
// submitted: noratheexplora
