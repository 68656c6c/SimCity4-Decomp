// flags: o1
// cGZSndMgr (director 0xE9D3A40B, constructor 0x00969AF1, 0xA8 bytes): a
// system service (0x1AF85BFB) that dispatches sound messages: it keeps
// target lists per message id, handler and sink lists and a table of
// registered objects. The class name is from the Mac build, the others are inferred. Interfaces: the service (+0), a
// 32-slot dispatcher interface (+0x1C, vtable 0x00AD7300) and a 4-slot tick
// target (+0x20, vtable 0x00AD72F0).
#include <list>
#include <map>
#include "cRZUnknown.h"
#include "cRZCriticalSection.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cI5B34F0AF.h"
#include "cLockHolder.h"
#include "cGZSndMgr.h"

// Sets first to the first element; false if there is none.
// codegen-only: the container comes in as a reference; known only from the bytes.
template <class Container> inline bool GetFirst(Container &container, typename Container::iterator &first)
{
	first = container.begin();
	return first != container.end();
}

// Empties the two lists, the two hash tables, map3 and map5 under the lock; map4 stays as it is. The two walks do nothing with the elements.
#pragma code_seg(".text$0096966C")
bool cGZSndMgr::Shutdown()
{
	cLockHolder holder(*lock);

	tListB::iterator listEnd = list2.end();
	for (tListB::iterator node = list2.begin(); node != listEnd; ++node)
	{
	}
	cnt2++;
	list2.clear();
	cnt2--;

	hashB.Clear();
	cntA++;
	hashA.Clear();
	cntA--;
	cnt1++;
	list1.clear();
	cnt1--;
	cnt3++;
	map3.Clear();
	cnt3--;

	if (!map5.empty())
	{
		MapZ::iterator entry;
		if (GetFirst(map5, entry))
		{
			MapZ::iterator last = map5.end();
			do
				++entry;
			while (entry != last);
		}
		map5.clear();
	}
	inited = false;
	return true;
}
#pragma code_seg()
