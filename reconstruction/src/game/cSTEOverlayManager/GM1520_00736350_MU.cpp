#include <new>
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736350")
// The loop of std::uninitialized_copy()
template <> cSTEOverlayManager::cDecal *std::__uninitialized_copy(cSTEOverlayManager::cDecal *first, cSTEOverlayManager::cDecal *last, cSTEOverlayManager::cDecal *result, const std::__false_type &)
{
	for (; first != last; ++first, ++result)
		new (result) cSTEOverlayManager::cDecal(*first);
	return result;
}
#pragma code_seg()
