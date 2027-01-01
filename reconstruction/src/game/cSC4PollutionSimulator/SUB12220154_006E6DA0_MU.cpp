#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Occupant.h"
#include "cISC4ResidentialSimulator.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

// The list of the headers with the allocator of the game written out: the original expands its calls here.
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tSortedList_006E6DA0;

// codegen-only: this is the list's own base destructor (0x413FE0: clear, then free the head node)
// written out as a noinline specialization, because cl inlines the template's copy at the end of
// the function while the original calls it on every exit.
template <> inline __declspec(noinline) std::_List_base<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> >::~_List_base()
{
	clear();
	_M_node.deallocate(_M_node._M_data, 1);
}

inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }

extern SC4Percentage gDefaultRecyclingEffect_006E6DA0;   // 0xB49BC4

#pragma code_seg(".text$006E6DA0")
void cSC4PollutionSimulator::CalculateRecyclingCenterEffect()
{
	float demand = (float)residentialSimulator->GetPopulation();
	SC4Percentage effect;
	tSortedList_006E6DA0 sorted;
	if (!recyclingCenterCount)
	{
		recyclingCenterEffect = gDefaultRecyclingEffect_006E6DA0;
		return;
	}
	tSortedList_006E6DA0 &centers = reinterpret_cast<tSortedList_006E6DA0 &>(recyclingCenters);
	tSortedList_006E6DA0::iterator end = centers.end();
	for (tSortedList_006E6DA0::iterator it = centers.begin(); it != end; ++it)
	{
		if (GetRecyclingCenterCurrentCapacity(*it, effect))
		{
			tSortedList_006E6DA0::iterator pos;
			for (pos = sorted.begin(); pos != sorted.end(); ++pos)
			{
				SC4Percentage other;
				if (GetRecyclingCenterCurrentCapacity(*pos, other) && other <= effect)
					break;
			}
			sorted.insert(pos, *it);
		}
	}
	centers = sorted;

	float served = 0;
	float capacity = 0;
	float weighted = 0;
	for (tSortedList_006E6DA0::iterator center = centers.begin(); center != centers.end(); ++center)
	{
		if (!(served < demand))
			break;
		cISC4Occupant *occupant = *center;
		if (cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x68ed1736, capacity))
		{
			served = capacity + served;
			SC4Percentage centerEffect;
			if (GetRecyclingCenterCurrentCapacity(occupant, centerEffect))
				weighted = centerEffect * capacity + weighted;
		}
	}
	if (served > 0.0f)
		recyclingCenterEffect = weighted / Max(served, demand);
	else
		recyclingCenterEffect = gDefaultRecyclingEffect_006E6DA0;
}
#pragma code_seg()
