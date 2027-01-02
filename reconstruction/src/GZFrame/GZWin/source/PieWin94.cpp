// flags: o1
#include <float.h>
#include <math.h>
#include <vector>
#include "cGZGraph.h"

extern const float gFloatMin;   // 0x00A81054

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
	virtual void C23() = 0; virtual void GetLeftOfBar() = 0; virtual void C25() = 0; virtual void C26() = 0;
	virtual void C27() = 0; virtual void GetRectOfBarsInCategory() = 0;
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize) = 0;   // 29
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // 30
	virtual void DrawGraphData(cIGZBuffer *buffer) = 0;   // 31
	virtual void C32() = 0; virtual void C33() = 0;
	virtual float GetHighestAxisValue(int32_t axis) = 0;   // 34
	virtual float GetLowestAxisValue(int32_t axis) = 0;   // 35
	virtual void CalculateBarWidthAndSpacing() = 0; virtual void CalculateMaximumBarWidth() = 0;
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
	virtual void C23(); virtual void GetLeftOfBar(); virtual void C25(); virtual void C26();
	virtual void C27(); virtual void GetRectOfBarsInCategory();
	virtual void C32(); virtual void C33();
	virtual void CalculateBarWidthAndSpacing(); virtual void CalculateMaximumBarWidth();
	virtual cIGZGraph *AsIGZGraph() { return this; }
	int32_t mode;
	int32_t orientation;
	std::vector<std::vector<float> > rows;   // +0x238
	std::vector<cElemB> elems;   // +0x244
	std::vector<cRZString> categoryNames;   // +0x250, ~vector is 0x00419140
	float f25c, f260, f264;
};

extern const float gFloatEmpty94;   // 0x00A80AA0 (name inferred)

#pragma code_seg(".text$009B8F82")
float cGZBarGraph::GetHighestAxisValue(int32_t axis)
{
	float result = -FLT_MAX;
	if (mode == 0)
	{
		if (rows.empty())
			return gFloatEmpty94;
		uint32_t n = rows.size();
		std::vector<uint32_t> sizes;
		uint32_t maxCols = 0;
		for (uint32_t r = 0; r < n; r++)
		{
			uint32_t sz = rows[r].size();
			sizes.push_back(sz);
			if (sz > maxCols)
				maxCols = sz;
		}
		for (uint32_t c = 0; c < maxCols; c++)
		{
			float sum = 0;
			for (uint32_t r = 0; r < n; r++)
				if (c < sizes[r])
				{
					float v = rows[r][c];
					if (v > gFloatMin)
						sum += v;
				}
			if (sum > result)
				result = sum;
		}
	}
	else
	{
		uint32_t n = rows.size();
		for (uint32_t r = 0; r < n; r++)
		{
			uint32_t m = rows[r].size();
			for (uint32_t c = 0; c < m; c++)
			{
				float v = rows[r][c];
				if (v > result)
					result = v;
			}
		}
	}
	return result;
}

#pragma code_seg(".text$009B90D4")
float cGZBarGraph::GetLowestAxisValue(int32_t axis)
{
	float result = FLT_MAX;
	if (mode == 0)
	{
		if (rows.empty())
			return gFloatEmpty94;
		uint32_t n = rows.size();
		std::vector<uint32_t> sizes;
		uint32_t maxCols = 0;
		for (uint32_t r = 0; r < n; r++)
		{
			uint32_t sz = rows[r].size();
			sizes.push_back(sz);
			if (sz > maxCols)
				maxCols = sz;
		}
		for (uint32_t c = 0; c < maxCols; c++)
		{
			float sum = 0;
			for (uint32_t r = 0; r < n; r++)
				if (c < sizes[r])
				{
					float v = rows[r][c];
					if (v < gFloatMin)
						sum += v;
				}
			if (sum < result)
				result = sum;
		}
	}
	else
	{
		uint32_t n = rows.size();
		for (uint32_t r = 0; r < n; r++)
		{
			uint32_t m = rows[r].size();
			for (uint32_t c = 0; c < m; c++)
			{
				float v = rows[r][c];
				if (v < result)
					result = v;
			}
		}
	}
	return result;
}

#pragma code_seg(".text$009B952D")
void __stdcall PieNormalizeAbs(std::vector<float> *in, std::vector<float> *out)
{
	std::vector<float> *v = in;
	float &sum = *(float *)&in;
	sum = 0;
	for (std::vector<float>::iterator it = v->begin(); it != v->end(); ++it)
		sum += (float)fabs(*it);
	if (sum <= 0.0001f)
		sum = 0.0001f;
	sum = 1.0f / sum;
	for (std::vector<float>::iterator it = v->begin(); it != v->end(); ++it)
	{
		float t = (float)(fabs(*it) * sum);
		out->push_back(t);
	}
}

#pragma code_seg(".text$009B963D")
MiscGraphTextInfo *cGZGraph::AddMiscGraphTextInfo()
{
	MiscGraphTextInfo *s = new MiscGraphTextInfo;
	AddDynamicGraphObject(s);
	return s;
}

#pragma code_seg()
