#ifndef SC4_CISC4TRACTDEVELOPER_H
#define SC4_CISC4TRACTDEVELOPER_H
// cISC4TractDeveloper: 15 slots, class table 0x00AB3118 of cSC4TractDeveloper. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll),
// work/gx/classtables.
// The result of slots 5 to 7, 10, 12 and 14 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <list>
#include <vector>
#include "gzcom.h"
#include "cISC4BuildingDevelopmentSimulator.h"

class cISC4TractDeveloper : public cIGZUnknown
{
public:
	typedef int32_t Outcome;   // an enum on the Mac: why an attempt to build failed

	virtual bool Init() = 0;   // slot 3, 0x00707780
	virtual bool Shutdown() = 0;   // 0x0070B210
	virtual int32_t Grow(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile, std::list<Outcome> &outcomes, bool &retry) = 0;   // slot 5, 0x0070D130, more than 0: success
	virtual int32_t Decline(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile) = 0;   // 0x00709200, the same
	virtual void UpdatePopulation(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile) = 0;   // 0x00706BC0
	virtual uint32_t GetCurrentStyle() const = 0;   // 0x0070C8D0
	virtual const std::vector<uint32_t> &GetActiveStyles() const = 0;   // 0x0070C840
	virtual void SetActiveStyles(const std::vector<uint32_t> &styles) = 0;   // slot 10, 0x00707470
	virtual bool IsUsingAllStylesAtOnce() const = 0;   // 0x0070C850
	virtual void UseAllStylesAtOnce(bool useAll) = 0;   // 0x0070C860
	virtual int32_t GetYearsBetweenStyleChanges() const = 0;   // 0x00407BA0
	virtual void SetYearsBetweenStyleChanges(int32_t years) = 0;   // slot 14, 0x0070C880
};

#endif
