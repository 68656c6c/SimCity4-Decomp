#ifndef SC4_CIGZWINOUTLINE_H
#define SC4_CIGZWINOUTLINE_H
// cIGZWinOutline (IID 0xE303E5AE): a window that draws its outline, a rectangle or a polygon; 19 slots, vtable 0x00AE1A78 (work/gx/classtables/fnslots.tsv).
// Names of slots 3 to 6 and 9 to 16: the Mac build (names/mac64_pairs.tsv). GetFillColorNative and GetShapePoly are ours.
#include "gzcom.h"

class cIGZWin;
struct cRZPoint;
struct cRZRect;

class cIGZWinOutline : public cIGZUnknown
{
public:
	virtual void SetFlags(uint32_t flags) = 0;   // slot 3
	virtual uint32_t GetFlags() = 0;
	virtual void SetColor(int32_t index, uint8_t red, uint8_t green, uint8_t blue) = 0;   // 0: fill colour, 1: dark, 2: light outline
	virtual void GetColor(int32_t index, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t GetFillColorNative() = 0;   // slot 7; 0x009CB449 does not take the place of cGZWin::GetFillColor() in the vtable of the window
	virtual void SetFillColor(uint32_t color) = 0;
	virtual void SetDarkOutlineColor(uint32_t color) = 0;
	virtual uint32_t GetDarkOutlineColor() = 0;   // slot 10
	virtual uint32_t GetLightOutlineColor() = 0;
	virtual void SetLightOutlineColor(uint32_t color) = 0;
	virtual bool SetShapePoly(int32_t count, const cRZPoint *vertices, bool resize, bool shrink) = 0;
	virtual void ResizeToFitVertexBounds(bool shrink) = 0;
	virtual void GetVertexBounds(cRZRect &bounds) const = 0;
	virtual int32_t GetPolyCount() const = 0;
	virtual bool GetShapePoly(cRZPoint *vertices) = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 18
};

#endif
