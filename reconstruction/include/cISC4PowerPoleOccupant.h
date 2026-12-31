#ifndef SC4_CISC4POWERPOLEOCCUPANT_H
#define SC4_CISC4POWERPOLEOCCUPANT_H

#include "gzcom.h"

// The occupant interface names below are guesses from how this function uses them.
struct cISC4PowerPoleOccupant : cIGZUnknown
{
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void GetCell(int &x, int &z);   // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual bool vfn_0x34();   // +0x34
};

#endif
