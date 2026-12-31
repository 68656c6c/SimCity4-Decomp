#ifndef SC4_CISC4DISASTERINSTANCEFIRE_H
#define SC4_CISC4DISASTERINSTANCEFIRE_H
// cISC4DisasterInstanceFire: 17 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cISC4Occupant;
template <class T> struct SC4Rect;

class cISC4DisasterInstanceFire : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Update() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Ignite(cISC4Occupant *pOccupant, bool bIgnorePause, uint32_t dwFireIID, bool bTeleport) = 0;
	virtual bool IgniteCell(uint32_t dwCellX, uint32_t dwCellZ, bool bUseProbability, bool bTeleport, uint32_t dwFireIID) = 0;
	virtual bool ExtinguishCell(uint32_t dwCellX, uint32_t dwCellZ, uint32_t dwUnknown) = 0;
	virtual bool QuickBurnCell(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual bool IgniteCellRadius(uint32_t dwCenterX, uint32_t dwCenterZ, float fRadiusX, float fRadiusZ) = 0;   // slot 10
	virtual bool Extinguish(cISC4Occupant *pOccupant) = 0;
	virtual bool BurnDown(cISC4Occupant *pOccupant) = 0;
	virtual int32_t SetCause(uint32_t dwCause) = 0;
	virtual int32_t GetCause() = 0;
	virtual int32_t GetFireCountInCellRect(SC4Rect<int32_t> &sRect) = 0;
	virtual int32_t GetFireCount() = 0;
};

#endif
