#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00735CB0")
// The loop of std::copy()
template <> cSTEOverlayManager::cOverlay *std::__copy(const cSTEOverlayManager::cOverlay *first, const cSTEOverlayManager::cOverlay *last, cSTEOverlayManager::cOverlay *result, const std::random_access_iterator_tag &, int *)
{
	for (int count = last - first; count > 0; --count)
	{
		*result = *first;
		++first;
		++result;
	}
	return result;
}
#pragma code_seg()
