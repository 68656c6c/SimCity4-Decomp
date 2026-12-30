// flags: o1
#include <vector>
#include "cGZGraph.h"

struct cPiePt { float x, y; };
typedef std::vector<cPiePt> cPieRow;
struct cPieScreenPt { int32_t x, y; };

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
	virtual void C30(cIGZBuffer *c, cPieScreenPt *pt, int32_t row) = 0;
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
	virtual void C30(cIGZBuffer *c, cPieScreenPt *pt, int32_t row);
	virtual cIGZGraph *AsIGZGraph();
	uint8_t flag230;
	std::vector<cPieRow> rows;   // +0x234
	std::vector<cElemC> elems;   // +0x240
	cIGZFont *symbolFont;   // +0x24C
	int32_t i250;
};

template <int N> struct cPieIdx {};
template <int N> struct cPieFill : cPieFill<N - 1> { virtual void f(cPieIdx<N>) = 0; };
template <> struct cPieFill<0> : cIGZUnknown {};
class cIGZFont : public cPieFill<52>
{
public:
	virtual bool LockSurfaceForFontUse(void *surface) = 0;   // 55
	virtual bool UnlockSurfaceForFontUse(void *surface) = 0;   // 56
};

#pragma code_seg(".text$009B63F8")
void cGZScatterGraph::DrawGraphData(cIGZBuffer *buffer)
{
	uint32_t rowCount = rows.size();
	if (rowCount != 0)
	{
		uint32_t pointCount = rows[0].size();
		if (pointCount != 0 && symbolFont->LockSurfaceForFontUse(buffer))
		{
			for (uint32_t j = 0; j < rowCount; j++)
			{
				const cPieRow &row = rows[j];
				uint8_t connect = elems[j].b20;
				cPieScreenPt previous, current;
				for (uint32_t k = 0; k < pointCount; k++)
				{
					float x = row[k].x;
					float y = row[k].y;
					current.x = ValueToPixel(0, x, 1);
					current.y = ValueToPixel(1, y, 1);
					if (connect && k > 0)
						DrawLine(buffer, previous.x, previous.y, current.x, current.y, elems[j].i8, 1);
					previous = current;
					C30(buffer, &current, j);
				}
			}
			symbolFont->UnlockSurfaceForFontUse(buffer);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
