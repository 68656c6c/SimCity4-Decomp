#ifndef SC4_CIGZWINFLATRECT_H
#define SC4_CIGZWINFLATRECT_H
// cIGZWinFlatRect (IID 0xC2AFA76F, registry name IGZWinFlatRect): a filled rectangle with edge lines; 20 slots, vtable 0x00AE2050 at +0xD8 of cGZWinFlatRect.
// Names of slots 12 and 17 to 19: the Mac build (work/gx/classtables/fnslots.tsv); those of the edge colours and of slots 13 and 14 are ours.
#include "gzcom.h"

class cIGZWin;
struct cRZRect;

// (slots 4-7 have cIGZWin's names so that one override serves both)
class cIGZWinFlatRect : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	// (cl numbers overloads in reverse order of declaration)
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 5
	virtual void SetFillColor(uint32_t color) = 0;   // slot 4
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // slot 7
	virtual uint32_t GetFillColor() = 0;   // slot 6
	virtual void SetEdgeColorNative(uint32_t color) = 0;
	virtual void SetEdgeColorRGB(uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void SetEdgeColor(uint32_t edge, uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void GetEdgeColor(uint32_t edge, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual bool SetOutlineFlags(uint8_t flags) = 0;
	virtual uint32_t GetEdgeFlags() = 0;
	virtual uint32_t GetEdgeFlag(uint8_t flag) = 0;
	virtual void SetEdgeColorsNative(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom) = 0;
	virtual void GetEdgeColorsNative(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom) = 0;
	virtual bool AutoSize(const cRZRect &bounds) = 0;
	virtual bool SetSizeMode(uint8_t sizeMode) = 0;
	virtual uint32_t GetSizeMode() = 0;
};

#endif
