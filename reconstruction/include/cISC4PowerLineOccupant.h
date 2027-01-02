#ifndef SC4_CISC4POWERLINEOCCUPANT_H
#define SC4_CISC4POWERLINEOCCUPANT_H
// cISC4PowerLineOccupant (IID 0xC98F3B24): 8 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Slots 3, 4, 5 and 7 return nothing in the program (0x00649290, 0x006492D0, 0x00649330, 0x006493A0); gzcom-dll has a result there.
#include "gzcom.h"

struct cISC4PowerPoleOccupant;

class cISC4PowerLineOccupant : public cIGZUnknown
{
public:
	virtual void GetConnectedPoles(cISC4PowerPoleOccupant *&, cISC4PowerPoleOccupant *&, bool &) = 0;   // slot 3
	virtual void SetConnectedPoles(cISC4PowerPoleOccupant *, cISC4PowerPoleOccupant *, bool) = 0;
	virtual void GetCell(uint32_t &, uint32_t &) = 0;
	virtual bool IsPreview() = 0;
	virtual void SetPreview(bool) = 0;
};

#endif
