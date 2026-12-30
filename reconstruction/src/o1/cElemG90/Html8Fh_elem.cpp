// flags: o1
// cHW-area helpers: a cRZString-derived entry with an XH member at +0x14 and
// three owned cRZString copies at +0x28/+0x2C/+0x30 (names inferred).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

// element record with a cRZString base (copy constructor at 0x8FFE11)
struct cElemG90
{
	cRZString base;
	int32_t i14, i18, i1c, i20;
	uint8_t b24, b25;
	cElemG90(const cElemG90 &o);   // 0x8FFE11
};

#pragma code_seg(".text$008FFE11")
cElemG90::cElemG90(const cElemG90 &o) : base(o.base, 0, (uint32_t)-1)
{
	i14 = o.i14;
	i18 = o.i18;
	i1c = o.i1c;
	i20 = o.i20;
	b24 = o.b24;
	b25 = o.b25;
}
#pragma code_seg()
