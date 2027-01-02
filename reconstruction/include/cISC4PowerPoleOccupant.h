#ifndef SC4_CISC4POWERPOLEOCCUPANT_H
#define SC4_CISC4POWERPOLEOCCUPANT_H
// cISC4PowerPoleOccupant (IID 0xA8C86142): 15 slots, class table 0x00AA9CB8. The names of the functions and their parameters are those of
// cSC4PowerPoleOccupant in the Mac builds, in the order of its class table 0x00AA9EB0. The results are those of the functions in that table.
#include <vector>
#include "gzcom.h"
#include "SC4Point.h"

class cISC4Occupant;

struct cISC4PowerPoleOccupant : public cIGZUnknown
{
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual int32_t GetNumberOfConnections() = 0;
	virtual bool GetWireCells(int32_t index, std::vector<SC4Point<uint32_t> > &cells) = 0;
	virtual void BreakAllConnectionsAtDestination(bool silent) = 0;
	virtual cISC4PowerPoleOccupant *GetConnectionOccupant(int32_t index) = 0;
	virtual void GetCell(int32_t &x, int32_t &z) const = 0;
	virtual void InsertAllPowerLineOccupants() = 0;
	virtual int64_t GetCostOfDemolition() const = 0;   // slot 10
	virtual bool GetDistressed() = 0;
	virtual void SetDistressed(bool distressed) = 0;
	virtual bool IsPreview() = 0;
	virtual void SetPreview(bool preview) = 0;
};

#endif
