#ifndef SC4_CSC4SIMGRIDUINT32_H
#define SC4_CSC4SIMGRIDUINT32_H
// cSC4SimGridUint32, from src/game/cSC4CellRecordSimulator/SUB12222351_007110B0_MU.cpp.
#include "gzcom.h"
#include <vector>

class cSC4SimGridUint32
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual std::vector<std::vector<unsigned long> > &GetData();   // +0x60
};

#endif
