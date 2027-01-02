#include <new>
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$007362E0")
// The loop of std::uninitialized_copy()
template <> cSTEOverlayManager::cOverlay *std::__uninitialized_copy(cSTEOverlayManager::cOverlay *first, cSTEOverlayManager::cOverlay *last, cSTEOverlayManager::cOverlay *result, const std::__false_type &)
{
	cSTEOverlayManager::cOverlay *current = result;
	for (; first != last; ++first, ++current)
		new (current) cSTEOverlayManager::cOverlay(*first);
	return current;
}
#pragma code_seg()
