#ifndef SC4_CGZWINOUTLINE_H
#define SC4_CGZWINOUTLINE_H
// cGZWinOutline (Mac name; constructor 0x009CBBFF): the interface cIGZWinOutline is the first base (+0), cGZWin the second (+4).
// Vtables 0x00AE1A28 (the interface as a base), 0x00AE1A78 (interface), 0x00AE1AC8 (window). Names of the methods: the Mac build
// (names/mac64_pairs.tsv); ClearScanlines and the names of the members are ours.
#include <list>
#include <vector>
#include "cGZWin.h"
#include "cIGZWinOutline.h"
#include "cRZRect.h"

class cGZWinOutline : public cIGZWinOutline, public cGZWin
{
public:
	enum
	{
		kFlagDarkFirst = 2,    // the dark colour at the left and the top, the light one at the right and the bottom
		kFlagLightFirst = 4,   // the other way round
		kFlagPoly = 0x10,      // the polygon of SetShapePoly instead of the rectangle
		kFlagFill = 0x20
	};

	cGZWinOutline();   // 0x009CBBFF
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CD718 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009CB247
	virtual uint32_t AddRef();   // 0x009D6090
	virtual uint32_t Release();   // 0x009D6098
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009CC1F8
	virtual void SetFillColor(uint32_t color);   // 0x009CB451
	virtual bool GZPaint();   // 0x009CB57C
	virtual ~cGZWinOutline();   // 0x009CBE2C
	virtual void SetFlags(uint32_t newFlags);   // 0x009CBD01
	virtual uint32_t GetFlags();   // 0x009683E0
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue);   // 0x009CB390
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue);   // 0x009CB3FC
	virtual uint32_t GetFillColorNative();   // 0x009CB449
	virtual void SetDarkOutlineColor(uint32_t color);   // 0x009CB459
	virtual uint32_t GetDarkOutlineColor();   // 0x009CB4D5
	virtual uint32_t GetLightOutlineColor();   // 0x009CB500
	virtual void SetLightOutlineColor(uint32_t color);   // 0x009CB497
	virtual bool SetShapePoly(int32_t count, const cRZPoint *vertices, bool resize, bool shrink);   // 0x009CC050
	virtual void ResizeToFitVertexBounds(bool shrink);   // 0x009CB269
	virtual void GetVertexBounds(cRZRect &bounds) const;   // 0x009CB2EE
	virtual int32_t GetPolyCount() const;   // 0x009CB303
	virtual bool GetShapePoly(cRZPoint *vertices);   // 0x009CB317
	virtual cIGZWin *AsIGZWin();   // 0x009CFA36
	void ClearScanlines();   // 0x009CBE10
	void BuildScanlines();   // 0x009CBEEE

protected:
	uint32_t outlineFlags;       // +0xDC
	uint32_t darkOutlineColor;   // +0xE0 (0xFFrrggbb)
	uint32_t lightOutlineColor;  // +0xE4
	int32_t pointCount;          // +0xE8
	cRZPoint *points;            // +0xEC
	bool scanlinesBuilt;         // +0xF0
	cRZRect vertexBounds;        // +0xF4
	std::vector<std::list<uint32_t> > scanlines;   // +0x104: where the lines of the polygon cross each row, for the fill; uint32_t: 0x009CBEEE converts what it appends
};

#endif
