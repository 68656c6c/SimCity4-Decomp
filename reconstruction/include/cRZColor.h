#ifndef SC4_CRZCOLOR_H
#define SC4_CRZCOLOR_H
// cRZColor: a packed colour of 4 bytes, 0xAARRGGBB, opaque black unless set (its constructor, 0x008FE5AC, writes 0xFF000000;
// the constructors of cGZWinText and cGZWinSpinner pass it to the array constructor). The constructors of cGZWin set their colour to opaque white.
// A class of its own and not a plain number: cGZWin has SetFillColor(cRZColor) and SetFillColor(uint32_t) side by side,
// and the constructor of cGZWinBtn (0x009B1D26) writes the four bytes one by one before it passes the colour by value.
#include "gzcom.h"

struct cRZColor
{
	cRZColor() : value(0xFF000000) {}   // 0x008FE5AC
	explicit cRZColor(uint32_t packed) : value(packed) {}
	operator uint32_t() const { return value; }
	cRZColor &operator=(uint32_t packed) { value = packed; return *this; }

	// By byte, as the program does it: PlotPresent (0x0099C498) does not match with shifts. The numbers assume the
	// low byte first; on a machine with the other order only these three change.
	uint8_t Red() const { return bytes[2]; }
	uint8_t Green() const { return bytes[1]; }
	uint8_t Blue() const { return bytes[0]; }

	union
	{
		uint32_t value;
		uint8_t bytes[4];
	};
};

#endif
