#include <list>
#include <vector>
#include <new>
#include <stddef.h>
#include "cGZAllocatorServiceSTLAllocator.h"

struct cISC4Occupant_00700490;
typedef std::list<cISC4Occupant_00700490 *, cGZAllocatorServiceSTLAllocator<cISC4Occupant_00700490 *> > OccupantList_00700490;
// The game's vector::resize (0x700430) takes the value by reference; this repo's STLport takes it by value.
// codegen-only: noinline with the body visible, so that cl knows the temporary list does not escape through it.
template <class T> struct GameVector_00700490 : std::vector<T>
{
	__declspec(noinline) void resize(size_t count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};
struct OccupantListTable_00700490
{
	GameVector_00700490<OccupantList_00700490> lists;
	void SetCount(uint32_t count);
};

#pragma code_seg(".text$00700490")
void OccupantListTable_00700490::SetCount(uint32_t count)
{
	lists.resize(count, OccupantList_00700490());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
