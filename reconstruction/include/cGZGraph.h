#ifndef SC4_CGZGRAPH_H
#define SC4_CGZGRAPH_H
// cGZGraph: the framework's window that draws a graph with a title, two axes, ticks and labels (constructor 0x009B7526, 0x22C bytes),
// and its interface cIGZGraph (IID 0x02CF2351, 55 slots). Base of cGZBarGraph, cGZScatterGraph, cGZPieGraph and cGZLineGraph, which draw
// the data and add an interface of their own at +0x22C.
// cGZWin is the first base (vtable 0x00ADE188, 178 slots, 151 of them its own), the interface the second at +0xD8 (vtable 0x00ADE450).
// Layout: the constructor sets every member at the offset given here, Shutdown (0x009B5990) releases them; the size is where the constructors
// of the derived classes put their next vtable (0x009B9DED, 0x009BA988).
// Slots: names and argument types come from the Mac build (work/gx/classtables, names/mac64_pairs.tsv), which has enums where this
// header has int32_t for axis (0: horizontal, 1: vertical), usage and rotation. Every method pops the bytes of the arguments declared here. Return
// types come from the code; names of parameters and members are ours. No slot name is overloaded, so the order of declaration
// is the order of the slots.
#include <stddef.h>
#include <list>
#include "gzcom.h"
#include "cGZWin.h"
#include "cRZRect.h"
#include "cRZString.h"

class cIGZBuffer;
class cIGZFont;
class MiscGraphArrow;
class MiscGraphLine;
class MiscGraphPicture;
class MiscGraphRect;
class MiscGraphTextInfo;
class DynamicGraphObject;

class cIGZGraph : public cIGZUnknown
{
public:
	virtual void SetBackgroundFill(bool filled) = 0;   // slot 3
	virtual void SetBackgroundOutline(bool outlined) = 0;   // slot 4
	virtual void SetBackgroundFillColor(uint32_t color) = 0;   // slot 5
	virtual void SetBackgroundOutlineColor(uint32_t color) = 0;   // slot 6
	virtual void SetBackgroundPattern(cIGZBuffer *pattern) = 0;   // slot 7
	virtual void SetGraphAreaOutlineAndFill(bool outlined, bool filled) = 0;   // slot 8
	virtual void SetGraphAreaOutlineColor(uint32_t color) = 0;   // slot 9
	virtual void SetGraphAreaFillColor(uint32_t color) = 0;   // slot 10
	virtual void SetGraphBackgroundPattern(cIGZBuffer *pattern) = 0;   // slot 11
	virtual void SetGraphArea(const cRZRect &area) = 0;   // slot 12: from the left top corner of the window
	virtual void GetGraphArea(cRZRect &area) = 0;   // slot 13
	virtual void CompleteRedraw(cIGZBuffer *buffer) = 0;   // slot 14: 0: the buffer of the window
	virtual void SetAxisMinValue(int32_t axis, float value) = 0;   // slot 15
	virtual void SetAxisMaxValue(int32_t axis, float value) = 0;   // slot 16
	virtual void SetAxisZeroPosition(int32_t axis, int32_t position) = 0;   // slot 17: 0x7FFFFFFF: not set
	virtual void SetAxisLineColor(uint32_t color) = 0;   // slot 18
	virtual void SetAxisLabel(int32_t axis, const cRZString &label, bool placeAutomatically) = 0;   // slot 19: true forgets the area of the label
	virtual void SetAxisLabelPosition(int32_t axis, cRZRect &area) = 0;   // slot 20
	virtual void SetAxisLabelFont(int32_t axis, cIGZFont *font, uint32_t color) = 0;   // slot 21: 0x80000000 keeps the color
	virtual void SetAxisLabelRotation(int32_t axis, int32_t rotation) = 0;   // slot 22: 0: none, 1: 90 degrees, 2: 180, 3: 270 (0x009B31E1)
	virtual void SetMajorTickUsage(int32_t axis, int32_t usage) = 0;   // slot 23: 0: off, else on
	virtual void SetMajorTickSpacing(int32_t axis, float spacing) = 0;   // slot 24
	virtual void SetMajorTickDivisions(int32_t axis, uint32_t count, bool avoidCrowding) = 0;   // slot 25: avoidCrowding: at least 4 pixels apart
	virtual void SetMajorTickGridUsage(int32_t axis, int32_t usage) = 0;   // slot 26: 0: off, else on
	virtual void SetMajorTickDecimalPlaces(int32_t axis, int32_t places) = 0;   // slot 27: 0 to 9; 0x80 in the member: automatic
	virtual void SetMajorTickLength(int32_t axis, int32_t length) = 0;   // slot 28
	virtual void SetAxisTickFont(int32_t axis, cIGZFont *font, uint32_t color) = 0;   // slot 29: 0x80000000 keeps the color
	virtual void SetAxisTickTextDrawing(int32_t axis, int32_t usage) = 0;   // slot 30: 0: off, else on
	virtual void SetTickColor(uint32_t color) = 0;   // slot 31
	virtual void SetMinorTickUsage(int32_t axis, int32_t usage) = 0;   // slot 32: 1: on, else off
	virtual void SetMinorTickSpacing(int32_t axis, float spacing) = 0;   // slot 33
	virtual void SetMinorTickDivisions(int32_t axis, uint32_t count, bool avoidCrowding) = 0;   // slot 34: avoidCrowding: at least 2 pixels apart; no minor ticks if that is more than half the major spacing
	virtual void SetMinorTickGridUsage(int32_t axis, int32_t usage) = 0;   // slot 35: 1: on, else off
	virtual void SetMinorTickLength(int32_t axis, int32_t length) = 0;   // slot 36
	virtual void SetTitle(const cRZString &title, bool placeAutomatically) = 0;   // slot 37: true forgets the area of the title
	virtual void SetTitlePosition(cRZRect &area) = 0;   // slot 38
	virtual void SetTitleFont(cIGZFont *font, uint32_t color) = 0;   // slot 39: 0x80000000 keeps the color
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize) = 0;   // slot 40
	virtual bool AllocateHitTestData(uint32_t size) = 0;   // slot 41: the number of bytes
	virtual void *GetHitTestResultData() = 0;   // slot 42
	virtual bool DrawLine(cIGZBuffer *buffer, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color, uint32_t width) = 0;   // slot 43
	virtual void DrawRectangleOutline(cIGZBuffer *buffer, const cRZRect &area, uint32_t color, uint32_t width) = 0;   // slot 44
	virtual bool Fill(cIGZBuffer *buffer, uint32_t color, const cRZRect &area, float unknown) = 0;   // slot 45
	virtual bool Blt(cIGZBuffer *source, cIGZBuffer *target, const cRZRect &sourceArea, const cRZRect &targetArea) = 0;   // slot 46
	virtual void AddDynamicGraphObject(DynamicGraphObject *object) = 0;   // slot 47
	virtual void RemoveDynamicGraphObject(DynamicGraphObject *object) = 0;   // slot 48
	virtual MiscGraphTextInfo *AddMiscGraphTextInfo() = 0;   // slot 49
	virtual MiscGraphLine *AddMiscGraphLine() = 0;   // slot 50
	virtual MiscGraphRect *AddMiscGraphRect() = 0;   // slot 51
	virtual MiscGraphArrow *AddMiscGraphArrow() = 0;   // slot 52
	virtual MiscGraphPicture *AddMiscGraphPicture() = 0;   // slot 53
	virtual cIGZWin *AsIGZWin() = 0;   // slot 54
};

// something that is drawn on top of a graph; the graph owns it (cGZGraph::dynamicObjects)
class DynamicGraphObject
{
public:
	virtual ~DynamicGraphObject() {}   // 0x009B4023
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer) {}   // 0x0096E960

	uint32_t unknown_0x04;
};

class MiscGraphTextInfo : public DynamicGraphObject
{
public:
	MiscGraphTextInfo();            // 0x009B810F
	virtual ~MiscGraphTextInfo();   // 0x009B8140
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer);   // 0x009B4040
	virtual bool Init();                                           // 0x009B8169
	virtual void SetFont(cIGZFont *font, uint32_t color);          // 0x009B2713, keeps a color that is not set

	cRZString text;             // +0x08
	cRZRect area;               // +0x1C
	int32_t alignment;          // +0x2C
	bool outlined;              // +0x30
	uint32_t outlineColor;      // +0x34
	bool filled;                // +0x38
	uint32_t fillColor;         // +0x3C
	cIGZFont *font;             // +0x40
	uint32_t color;             // +0x44, 0x80000000: not set
};

class MiscGraphLine : public DynamicGraphObject
{
public:
	MiscGraphLine() : color(0), width(1) {}   // in 0x009B5A50
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer);   // 0x009B26CC

	cRZRect line;               // +0x08, from left top to right bottom
	int32_t color;              // +0x18
	uint32_t width;             // +0x1C
};

class MiscGraphRect : public DynamicGraphObject
{
public:
	MiscGraphRect();            // 0x009B40EB
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer);   // 0x009B274F

	cRZRect area;               // +0x08
	bool outlined;              // +0x18
	uint32_t outlineWidth;      // +0x1C
	uint32_t outlineColor;      // +0x20
	bool filled;                // +0x24
	uint32_t fillColor;         // +0x28
};

class MiscGraphArrow : public DynamicGraphObject
{
public:
	MiscGraphArrow();           // 0x009B410B
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer);   // 0x009B27BD

	cRZRect line;               // +0x08, from left top to right bottom
	int32_t color;              // +0x18
	uint32_t width;             // +0x1C
	bool unknown_0x20;          // with one of these two set, DrawSelf calculates a head, but does not draw it
	bool unknown_0x21;
	int32_t unknown_0x24;       // 8
	float headAngle;            // +0x28, an eighth of a turn
};

class MiscGraphPicture : public DynamicGraphObject
{
public:
	MiscGraphPicture();            // 0x009B286A
	virtual ~MiscGraphPicture();   // 0x009B2881
	virtual void DrawSelf(cIGZGraph *graph, cIGZBuffer *buffer);   // 0x009B4151
	virtual bool Init() { return true; }
	virtual void SetBuffer(cIGZBuffer *buffer);                    // 0x009B28A2

	cIGZBuffer *picture;        // +0x08
	int32_t x, y;               // +0x0C
	bool relativeToGraphArea;   // +0x14
};

class cGZGraph : public cGZWin, public cIGZGraph
{
public:
	cGZGraph();   // 0x009B7526

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZGraph();   // 0x009B7729

	// its own slots
	virtual void LoadDefaultFonts();   // slot 151
	virtual void DrawBackground(cIGZBuffer *buffer);   // slot 152
	virtual void DrawGraphAreaBackground(cIGZBuffer *buffer);   // slot 153
	virtual void DrawAxes(cIGZBuffer *buffer);   // slot 154
	virtual void DrawTicks(cIGZBuffer *buffer, int32_t axes);   // slot 155: bit 0: the horizontal axis, bit 1: the vertical one
	virtual void DrawTickText(cIGZBuffer *buffer, int32_t axes);   // slot 156: the same bits
	virtual void DrawGraphData(cIGZBuffer *buffer);   // slot 157
	virtual void DrawDynamicObjects(cIGZBuffer *buffer);   // slot 158
	virtual void DrawTitles(cIGZBuffer *buffer);   // slot 159
	virtual int32_t ValueToPixel(int32_t axis, float value, bool clip);   // slot 160
	virtual float PixelToValue(int32_t axis, int32_t pixel, bool clip);   // slot 161
	virtual int32_t ValueAmountToPixelAmount(int32_t axis, float amount);   // slot 162
	virtual float PixelAmountToValueAmount(int32_t axis, int32_t amount);   // slot 163
	virtual float GetHighestAxisValue(int32_t axis);   // slot 164
	virtual float GetLowestAxisValue(int32_t axis);   // slot 165
	virtual void CalculateAxisZeroPosition(int32_t axis);   // slot 166
	virtual int32_t WindowPixelToGraphPixel(int32_t axis, int32_t pixel);   // slot 167
	virtual int32_t GraphPixelToWindowPixel(int32_t axis, int32_t pixel);   // slot 168
	virtual int32_t GetMaxTickLengthForAxis(int32_t axis);   // slot 169
	virtual void CommitDefaultValues();   // slot 170
	virtual void GetAutomaticTitleRect(cRZRect &area);   // slot 171
	virtual void GetAutomaticGraphAreaRect(cRZRect &area);   // slot 172
	virtual void GetAutomaticAxisLabelRect(int32_t axis, cRZRect &area);   // slot 173
	virtual void GetAutomaticAxisMinValue(int32_t axis, float &value);   // slot 174
	virtual void GetAutomaticAxisMaxValue(int32_t axis, float &value);   // slot 175
	virtual void GetAutomaticAxisMajorTickSpacing(int32_t axis, float &spacing);   // slot 176
	virtual void GetAutomaticAxisMinorTickSpacing(int32_t axis, float &spacing);   // slot 177

	// cIGZGraph
	virtual void SetBackgroundFill(bool filled);
	virtual void SetBackgroundOutline(bool outlined);
	virtual void SetBackgroundFillColor(uint32_t color);
	virtual void SetBackgroundOutlineColor(uint32_t color);
	virtual void SetBackgroundPattern(cIGZBuffer *pattern);
	virtual void SetGraphAreaOutlineAndFill(bool outlined, bool filled);
	virtual void SetGraphAreaOutlineColor(uint32_t color);
	virtual void SetGraphAreaFillColor(uint32_t color);
	virtual void SetGraphBackgroundPattern(cIGZBuffer *pattern);
	virtual void SetGraphArea(const cRZRect &area);
	virtual void GetGraphArea(cRZRect &area);
	virtual void CompleteRedraw(cIGZBuffer *buffer);
	virtual void SetAxisMinValue(int32_t axis, float value);
	virtual void SetAxisMaxValue(int32_t axis, float value);
	virtual void SetAxisZeroPosition(int32_t axis, int32_t position);
	virtual void SetAxisLineColor(uint32_t color);
	virtual void SetAxisLabel(int32_t axis, const cRZString &label, bool placeAutomatically);
	virtual void SetAxisLabelPosition(int32_t axis, cRZRect &area);
	virtual void SetAxisLabelFont(int32_t axis, cIGZFont *font, uint32_t color);
	virtual void SetAxisLabelRotation(int32_t axis, int32_t rotation);
	virtual void SetMajorTickUsage(int32_t axis, int32_t usage);
	virtual void SetMajorTickSpacing(int32_t axis, float spacing);
	virtual void SetMajorTickDivisions(int32_t axis, uint32_t count, bool avoidCrowding);
	virtual void SetMajorTickGridUsage(int32_t axis, int32_t usage);
	virtual void SetMajorTickDecimalPlaces(int32_t axis, int32_t places);
	virtual void SetMajorTickLength(int32_t axis, int32_t length);
	virtual void SetAxisTickFont(int32_t axis, cIGZFont *font, uint32_t color);
	virtual void SetAxisTickTextDrawing(int32_t axis, int32_t usage);
	virtual void SetTickColor(uint32_t color);
	virtual void SetMinorTickUsage(int32_t axis, int32_t usage);
	virtual void SetMinorTickSpacing(int32_t axis, float spacing);
	virtual void SetMinorTickDivisions(int32_t axis, uint32_t count, bool avoidCrowding);
	virtual void SetMinorTickGridUsage(int32_t axis, int32_t usage);
	virtual void SetMinorTickLength(int32_t axis, int32_t length);
	virtual void SetTitle(const cRZString &title, bool placeAutomatically);
	virtual void SetTitlePosition(cRZRect &area);
	virtual void SetTitleFont(cIGZFont *font, uint32_t color);
	virtual bool DoHitTest(cRZPoint &point, uint32_t &resultSize);
	virtual bool AllocateHitTestData(uint32_t size);
	virtual void *GetHitTestResultData();
	virtual bool DrawLine(cIGZBuffer *buffer, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color, uint32_t width);
	virtual void DrawRectangleOutline(cIGZBuffer *buffer, const cRZRect &area, uint32_t color, uint32_t width);
	virtual bool Fill(cIGZBuffer *buffer, uint32_t color, const cRZRect &area, float unknown);
	virtual bool Blt(cIGZBuffer *source, cIGZBuffer *target, const cRZRect &sourceArea, const cRZRect &targetArea);
	virtual void AddDynamicGraphObject(DynamicGraphObject *object);
	virtual void RemoveDynamicGraphObject(DynamicGraphObject *object);
	virtual MiscGraphTextInfo *AddMiscGraphTextInfo();
	virtual MiscGraphLine *AddMiscGraphLine();
	virtual MiscGraphRect *AddMiscGraphRect();
	virtual MiscGraphArrow *AddMiscGraphArrow();
	virtual MiscGraphPicture *AddMiscGraphPicture();
	virtual cIGZWin *AsIGZWin();

protected:
	friend struct cGZGraphLayout;

	int32_t unknown_0xDC;             // 1
	cRZRect graphArea;                // +0xE0, left 0x7FFFFFFF: not set
	bool fontsLoaded;                 // +0xF0
	cRZString title;                  // +0xF4
	cRZRect titleArea;                // +0x108
	cIGZFont *titleFont;              // +0x118
	uint32_t titleColor;              // +0x11C
	int32_t titleHeight;              // +0x120
	int32_t titleAlignment;           // +0x124
	uint32_t backgroundFillColor;     // +0x128
	bool backgroundFilled;            // +0x12C
	bool backgroundOutlined;          // +0x12D
	uint32_t backgroundOutlineColor;  // +0x130
	bool graphAreaFilled;             // +0x134
	uint32_t graphAreaFillColor;      // +0x138
	bool graphAreaOutlined;           // +0x13C
	uint32_t graphAreaOutlineColor;   // +0x140
	cIGZBuffer *backgroundPattern;    // +0x144
	cIGZBuffer *graphPattern;         // +0x148
	bool axesDrawn;                   // +0x14C
	// for each axis
	bool majorTicks[2];               // +0x14D
	bool minorTicks[2];               // +0x14F
	bool majorTickGrid[2];            // +0x151
	bool minorTickGrid[2];            // +0x153
	bool tickText[2];                 // +0x155
	int32_t axisLineColor;            // +0x158
	float minValue[2];                // +0x15C, FLT_MIN: not set
	float maxValue[2];                // +0x164
	float majorTickSpacing[2];        // +0x16C
	float minorTickSpacing[2];        // +0x174
	uint8_t decimalPlaces[2];         // +0x17C, 0x80: automatic
	int32_t majorTickLength[2];       // +0x180
	int32_t minorTickLength[2];       // +0x188
	int32_t tickColor;                // +0x190
	int32_t tickTextAlignment[2];     // +0x194
	int32_t zeroPosition[2];          // +0x19C
	cRZString labels[2];              // +0x1A4
	cRZRect labelAreas[2];            // +0x1CC
	int32_t labelAlignment[2];        // +0x1EC
	cIGZFont *labelFonts[2];          // +0x1F4
	uint32_t labelColors[2];          // +0x1FC
	cIGZFont *tickFonts[2];           // +0x204
	uint32_t tickTextColors[2];       // +0x20C
	int32_t labelRotation[2];         // +0x214
	uint32_t labelBackgroundColor;    // +0x21C, behind a label that is turned (0x009B31E1)
	void *hitTestData;                // +0x220
	uint32_t hitTestDataSize;         // +0x224
	std::list<DynamicGraphObject *> dynamicObjects;   // +0x228
};

struct cGZGraphLayout
{
	typedef char AtGraphArea[offsetof(cGZGraph, graphArea) == 0xE0 ? 1 : -1];
	typedef char AtFontsLoaded[offsetof(cGZGraph, fontsLoaded) == 0xF0 ? 1 : -1];
	typedef char AtTitle[offsetof(cGZGraph, title) == 0xF4 ? 1 : -1];
	typedef char AtTitleArea[offsetof(cGZGraph, titleArea) == 0x108 ? 1 : -1];
	typedef char AtTitleFont[offsetof(cGZGraph, titleFont) == 0x118 ? 1 : -1];
	typedef char AtTitleColor[offsetof(cGZGraph, titleColor) == 0x11C ? 1 : -1];
	typedef char AtTitleHeight[offsetof(cGZGraph, titleHeight) == 0x120 ? 1 : -1];
	typedef char AtTitleAlignment[offsetof(cGZGraph, titleAlignment) == 0x124 ? 1 : -1];
	typedef char AtBackgroundFillColor[offsetof(cGZGraph, backgroundFillColor) == 0x128 ? 1 : -1];
	typedef char AtBackgroundFilled[offsetof(cGZGraph, backgroundFilled) == 0x12C ? 1 : -1];
	typedef char AtBackgroundOutlined[offsetof(cGZGraph, backgroundOutlined) == 0x12D ? 1 : -1];
	typedef char AtBackgroundOutlineColor[offsetof(cGZGraph, backgroundOutlineColor) == 0x130 ? 1 : -1];
	typedef char AtGraphAreaFilled[offsetof(cGZGraph, graphAreaFilled) == 0x134 ? 1 : -1];
	typedef char AtGraphAreaFillColor[offsetof(cGZGraph, graphAreaFillColor) == 0x138 ? 1 : -1];
	typedef char AtGraphAreaOutlined[offsetof(cGZGraph, graphAreaOutlined) == 0x13C ? 1 : -1];
	typedef char AtGraphAreaOutlineColor[offsetof(cGZGraph, graphAreaOutlineColor) == 0x140 ? 1 : -1];
	typedef char AtBackgroundPattern[offsetof(cGZGraph, backgroundPattern) == 0x144 ? 1 : -1];
	typedef char AtGraphPattern[offsetof(cGZGraph, graphPattern) == 0x148 ? 1 : -1];
	typedef char AtAxesDrawn[offsetof(cGZGraph, axesDrawn) == 0x14C ? 1 : -1];
	typedef char AtMajorTicks[offsetof(cGZGraph, majorTicks) == 0x14D ? 1 : -1];
	typedef char AtMinorTicks[offsetof(cGZGraph, minorTicks) == 0x14F ? 1 : -1];
	typedef char AtMajorTickGrid[offsetof(cGZGraph, majorTickGrid) == 0x151 ? 1 : -1];
	typedef char AtMinorTickGrid[offsetof(cGZGraph, minorTickGrid) == 0x153 ? 1 : -1];
	typedef char AtTickText[offsetof(cGZGraph, tickText) == 0x155 ? 1 : -1];
	typedef char AtAxisLineColor[offsetof(cGZGraph, axisLineColor) == 0x158 ? 1 : -1];
	typedef char AtMinValue[offsetof(cGZGraph, minValue) == 0x15C ? 1 : -1];
	typedef char AtMaxValue[offsetof(cGZGraph, maxValue) == 0x164 ? 1 : -1];
	typedef char AtMajorTickSpacing[offsetof(cGZGraph, majorTickSpacing) == 0x16C ? 1 : -1];
	typedef char AtMinorTickSpacing[offsetof(cGZGraph, minorTickSpacing) == 0x174 ? 1 : -1];
	typedef char AtDecimalPlaces[offsetof(cGZGraph, decimalPlaces) == 0x17C ? 1 : -1];
	typedef char AtMajorTickLength[offsetof(cGZGraph, majorTickLength) == 0x180 ? 1 : -1];
	typedef char AtMinorTickLength[offsetof(cGZGraph, minorTickLength) == 0x188 ? 1 : -1];
	typedef char AtTickColor[offsetof(cGZGraph, tickColor) == 0x190 ? 1 : -1];
	typedef char AtTickTextAlignment[offsetof(cGZGraph, tickTextAlignment) == 0x194 ? 1 : -1];
	typedef char AtZeroPosition[offsetof(cGZGraph, zeroPosition) == 0x19C ? 1 : -1];
	typedef char AtLabels[offsetof(cGZGraph, labels) == 0x1A4 ? 1 : -1];
	typedef char AtLabelAreas[offsetof(cGZGraph, labelAreas) == 0x1CC ? 1 : -1];
	typedef char AtLabelAlignment[offsetof(cGZGraph, labelAlignment) == 0x1EC ? 1 : -1];
	typedef char AtLabelFonts[offsetof(cGZGraph, labelFonts) == 0x1F4 ? 1 : -1];
	typedef char AtLabelColors[offsetof(cGZGraph, labelColors) == 0x1FC ? 1 : -1];
	typedef char AtTickFonts[offsetof(cGZGraph, tickFonts) == 0x204 ? 1 : -1];
	typedef char AtTickTextColors[offsetof(cGZGraph, tickTextColors) == 0x20C ? 1 : -1];
	typedef char AtLabelRotation[offsetof(cGZGraph, labelRotation) == 0x214 ? 1 : -1];
	typedef char AtLabelBackgroundColor[offsetof(cGZGraph, labelBackgroundColor) == 0x21C ? 1 : -1];
	typedef char AtHitTestData[offsetof(cGZGraph, hitTestData) == 0x220 ? 1 : -1];
	typedef char AtHitTestDataSize[offsetof(cGZGraph, hitTestDataSize) == 0x224 ? 1 : -1];
	typedef char AtDynamicObjects[offsetof(cGZGraph, dynamicObjects) == 0x228 ? 1 : -1];
	typedef char Size[sizeof(cGZGraph) == 0x22C ? 1 : -1];
	typedef char TextInfoSize[sizeof(MiscGraphTextInfo) == 0x48 ? 1 : -1];
};

#endif
