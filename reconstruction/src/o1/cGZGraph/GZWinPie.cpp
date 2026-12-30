// flags: o1
#include "cGZGraph.h"
#include "cIGZBuffer.h"

class cIGZFont : public cIGZUnknown {};   // nothing of its own is used here

#pragma code_seg(".text$009B1E73")
bool cGZGraph::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x02CF2351)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZGraph *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B1E4A")
bool cGZGraph::Init()
{
	if (IsInitialized())
		return true;
	SetFlag(0x10000, true);
	return cGZWin::Init();
}

#pragma code_seg(".text$009B1EA0")
bool cGZGraph::GZPaint()
{
	CompleteRedraw(NULL);
	return true;
}

#pragma code_seg(".text$009B1EB0")
bool cGZGraph::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	CaptureMouse();
	return true;
}

#pragma code_seg(".text$009B1EBA")
bool cGZGraph::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
		ReleaseMouse();
	return true;
}

#pragma code_seg(".text$009B1ED3")
bool cGZGraph::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (IsMouseCaptured())
		IsPointInWindowWindowCoordinates(x, z);
	return true;
}

#pragma code_seg(".text$009B1EF7")
void cGZGraph::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009B1F1D")
void cGZGraph::SetGraphArea(const cRZRect &area)
{
	graphArea = area;
}

#pragma code_seg(".text$009B1F2F")
void cGZGraph::GetGraphArea(cRZRect &area)
{
	area = graphArea;
}

#pragma code_seg(".text$009B1F41")
void cGZGraph::SetBackgroundOutline(bool outlined)
{
	backgroundOutlined = outlined;
}

#pragma code_seg(".text$009B1F4B")
void cGZGraph::SetBackgroundFill(bool filled)
{
	backgroundFilled = filled;
}

#pragma code_seg(".text$009B1F55")
void cGZGraph::SetBackgroundFillColor(uint32_t color)
{
	backgroundFillColor = color;
}

#pragma code_seg(".text$009B1F5F")
void cGZGraph::SetBackgroundOutlineColor(uint32_t color)
{
	backgroundOutlineColor = color;
}

#pragma code_seg(".text$009B1F69")
void cGZGraph::SetGraphAreaOutlineAndFill(bool outlined, bool filled)
{
	graphAreaOutlined = outlined;
	graphAreaFilled = filled;
}

#pragma code_seg(".text$009B1F7A")
void cGZGraph::SetGraphAreaOutlineColor(uint32_t color)
{
	graphAreaOutlineColor = color;
}

#pragma code_seg(".text$009B1F84")
void cGZGraph::SetGraphAreaFillColor(uint32_t color)
{
	graphAreaFillColor = color;
}

#pragma code_seg(".text$009B1F8E")
void cGZGraph::SetBackgroundPattern(cIGZBuffer *pattern)
{
	if (pattern)
		pattern->AddRef();
	if (backgroundPattern)
		backgroundPattern->Release();
	backgroundPattern = pattern;
}

#pragma code_seg(".text$009B1FB5")
void cGZGraph::SetGraphBackgroundPattern(cIGZBuffer *pattern)
{
	if (pattern)
		pattern->AddRef();
	if (graphPattern)
		graphPattern->Release();
	graphPattern = pattern;
}

#pragma code_seg(".text$009B1FDC")
void cGZGraph::SetAxisMinValue(int32_t axis, float value)
{
	minValue[axis] = value;
}

#pragma code_seg(".text$009B1FEE")
void cGZGraph::SetAxisMaxValue(int32_t axis, float value)
{
	maxValue[axis] = value;
}

#pragma code_seg(".text$009B2000")
void cGZGraph::SetAxisZeroPosition(int32_t axis, int32_t position)
{
	zeroPosition[axis] = position;
}

#pragma code_seg(".text$009B2012")
void cGZGraph::SetAxisLabelPosition(int32_t axis, cRZRect &area)
{
	labelAreas[axis] = area;
}

#pragma code_seg(".text$009B202F")
void cGZGraph::SetAxisLabelFont(int32_t axis, cIGZFont *font, uint32_t color)
{
	if (font != labelFonts[axis])
	{
		if (font)
			font->AddRef();
		if (labelFonts[axis])
			labelFonts[axis]->Release();
		labelFonts[axis] = font;
	}
	if (color != 0x80000000)
		labelColors[axis] = color;
}

#pragma code_seg(".text$009B207B")
void cGZGraph::SetAxisLabelRotation(int32_t axis, int32_t rotation)
{
	labelRotation[axis] = rotation;
}

#pragma code_seg(".text$009B208D")
void cGZGraph::SetMajorTickUsage(int32_t axis, int32_t usage)
{
	majorTicks[axis] = usage != 0;
}

#pragma code_seg(".text$009B20A0")
void cGZGraph::SetMajorTickSpacing(int32_t axis, float spacing)
{
	majorTickSpacing[axis] = spacing;
}

#pragma code_seg(".text$009B211A")
void cGZGraph::SetMajorTickGridUsage(int32_t axis, int32_t usage)
{
	majorTickGrid[axis] = usage != 0;
}

#pragma code_seg(".text$009B212D")
void cGZGraph::SetMajorTickDecimalPlaces(int32_t axis, int32_t places)
{
	if (places < 0)
		places = 0;
	else if (places > 9)
		places = 9;
	decimalPlaces[axis] = (uint8_t)places;
}

#pragma code_seg(".text$009B214F")
void cGZGraph::SetMajorTickLength(int32_t axis, int32_t length)
{
	majorTickLength[axis] = length;
}

#pragma code_seg(".text$009B2161")
void cGZGraph::SetAxisTickTextDrawing(int32_t axis, int32_t usage)
{
	tickText[axis] = usage != 0;
}

#pragma code_seg(".text$009B2174")
void cGZGraph::SetAxisTickFont(int32_t axis, cIGZFont *font, uint32_t color)
{
	if (font != tickFonts[axis])
	{
		if (font)
			font->AddRef();
		if (tickFonts[axis])
			tickFonts[axis]->Release();
		tickFonts[axis] = font;
	}
	if (color != 0x80000000)
		tickTextColors[axis] = color;
}

#pragma code_seg(".text$009B21C0")
void cGZGraph::SetMinorTickUsage(int32_t axis, int32_t usage)
{
	minorTicks[axis] = usage == 1;
}

#pragma code_seg(".text$009B21D3")
void cGZGraph::SetMinorTickSpacing(int32_t axis, float spacing)
{
	minorTickSpacing[axis] = spacing;
}

#pragma code_seg(".text$009B2283")
void cGZGraph::SetMinorTickGridUsage(int32_t axis, int32_t usage)
{
	minorTickGrid[axis] = usage == 1;
}

#pragma code_seg(".text$009B2296")
void cGZGraph::SetMinorTickLength(int32_t axis, int32_t length)
{
	minorTickLength[axis] = length;
}

#pragma code_seg(".text$009B22A8")
void cGZGraph::SetTickColor(uint32_t color)
{
	tickColor = color;
}

#pragma code_seg(".text$009B22B5")
void cGZGraph::SetTitlePosition(cRZRect &area)
{
	titleArea = area;
}

#pragma code_seg(".text$009B22C7")
void cGZGraph::SetTitleFont(cIGZFont *font, uint32_t color)
{
	if (font != titleFont)
	{
		if (font)
			font->AddRef();
		if (titleFont)
			titleFont->Release();
		titleFont = font;
	}
	if (color != 0x80000000)
		titleColor = color;
}

#pragma code_seg(".text$009B2301")
void cGZGraph::GetAutomaticAxisMinValue(int32_t axis, float &value)
{
	float f = GetLowestAxisValue(axis);
	value = f;
	if (f >= 0.0f)
		f = 0.0f;
	else
		f *= 1.1111112f;
	value = f;
}

#pragma code_seg(".text$009B2333")
void cGZGraph::GetAutomaticAxisMaxValue(int32_t axis, float &value)
{
	float f = GetHighestAxisValue(axis);
	value = f;
	if (f <= 0.0f)
		f = 0.0f;
	else
		f *= 1.1111112f;
	value = f;
}

#pragma code_seg(".text$009B23F6")
void cGZGraph::GetAutomaticAxisMajorTickSpacing(int32_t axis, float &spacing)
{
	spacing = (maxValue[axis] - minValue[axis]) * 0.125f;
}

#pragma code_seg(".text$009B2417")
void cGZGraph::GetAutomaticAxisMinorTickSpacing(int32_t axis, float &spacing)
{
	spacing = majorTickSpacing[axis] * 0.5f;
}

#pragma code_seg(".text$009B2568")
float cGZGraph::GetHighestAxisValue(int32_t axis)
{
	return 90.0f;
}

#pragma code_seg(".text$009B2571")
float cGZGraph::GetLowestAxisValue(int32_t axis)
{
	return 0.0f;
}

#pragma code_seg(".text$009B257A")
int32_t cGZGraph::WindowPixelToGraphPixel(int32_t axis, int32_t pixel)
{
	if (axis == 0)
		return pixel - graphArea.left;
	if (axis == 1)
		return pixel - graphArea.top;
	return 0;
}

#pragma code_seg(".text$009B25A5")
int32_t cGZGraph::GraphPixelToWindowPixel(int32_t axis, int32_t pixel)
{
	if (axis == 0)
		return graphArea.left + pixel;
	if (axis == 1)
		return graphArea.top + pixel;
	return 0;
}

#pragma code_seg(".text$009B387A")
void cGZGraph::GetAutomaticTitleRect(cRZRect &area)
{
	int32_t bottom = titleHeight + 4;
	int32_t right = GetW() - 4;
	area.left = 4;
	area.top = 4;
	area.bottom = bottom;
	area.right = right;
}

// ---- the derived members of the family: each adds an interface at +0x22C.

class cIGZLineGraph : public cIGZUnknown { public: virtual void SlotF3() = 0; };
class cIGZBarGraph : public cIGZUnknown { public: virtual void SlotB3() = 0; };
class cIGZScatterGraph : public cIGZUnknown { public: virtual void SlotD3() = 0; };
class cIGZPieGraph : public cIGZUnknown { public: virtual void SlotE3() = 0; };

class cGZLineGraph : public cGZGraph, public cIGZLineGraph
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
};

class cGZBarGraph : public cGZGraph, public cIGZBarGraph
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cGZScatterGraph : public cGZGraph, public cIGZScatterGraph
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cGZPieGraph : public cGZGraph, public cIGZPieGraph
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#pragma code_seg(".text$009B28C9")
bool cGZLineGraph::Init()
{
	return cGZGraph::Init();
}

#pragma code_seg(".text$009B28CE")
bool cGZLineGraph::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x12CF2351)
		return cGZGraph::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZLineGraph *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2943")
bool cGZBarGraph::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x22CF2351)
		return cGZGraph::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZBarGraph *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2A38")
bool cGZScatterGraph::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x32CF2351)
		return cGZGraph::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZScatterGraph *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009B2BEF")
bool cGZPieGraph::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x42CF2351)
		return cGZGraph::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZPieGraph *>(this);
	AddRef();
	return true;
}
#pragma code_seg()
