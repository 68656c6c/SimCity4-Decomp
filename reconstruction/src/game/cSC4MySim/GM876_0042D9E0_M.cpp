#include "cISC4City.h"
#include "cISC4TrafficSimulator.h"
#include "cSC4MySim.h"
#include "SC4Rect.h"

// Slots are numbered after the calls below: there is no header of this interface yet.
class cISC4PathFinder : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14(int32_t unknown) = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24(int32_t unknown) = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48(int32_t unknown) = 0;
	virtual void vfn_0x4c(SC4Rect<int32_t> start) = 0;
	virtual void vfn_0x50(SC4Rect<int32_t> destination) = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual int32_t vfn_0x5c() = 0;    // finds the path, 1: there is one
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual float vfn_0x68() = 0;      // its cost
};

extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$0042D9E0")
// Looks for a path from the residence to the job. The Sim loses the job when there is none.
bool cSC4MySim::CheckCommute()
{
	cISC4TrafficSimulator *trafficSimulator = gCity->GetTrafficSimulator();
	bool found = false;
	cISC4PathFinder *pathFinder = 0;
	if ((!mJob && !mJobCity) || !mResidence)
		return false;
	trafficSimulator->CreatePathFinder(&pathFinder);
	if (!pathFinder)
		return false;
	SC4Rect<int32_t> start, destination;
	mResidence->AsOccupant()->GetBoundingCityCells(start);
	if (mJob)
		mJob->AsOccupant()->GetBoundingCityCells(destination);
	else
	{
		destination.left = mJobCellX;
		destination.top = mJobCellZ;
		destination.right = mJobCellX;
		destination.bottom = mJobCellZ;
	}
	pathFinder->vfn_0x14(1);
	pathFinder->vfn_0x24(3);
	pathFinder->vfn_0x48(1);
	pathFinder->vfn_0x4c(start);
	pathFinder->vfn_0x50(destination);
	if (pathFinder->vfn_0x5c() == 1)
	{
		found = true;
		mCommuteCost = (int32_t)pathFinder->vfn_0x68();
	}
	else
		FailCommute();
	if (pathFinder)
		pathFinder->Release();
	return found;
}
#pragma code_seg()
