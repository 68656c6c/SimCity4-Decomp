#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00735D10")
// The loop of std::copy()
template <> cSTEOverlayManager::cDecal *std::__copy(const cSTEOverlayManager::cDecal *first, const cSTEOverlayManager::cDecal *last, cSTEOverlayManager::cDecal *result, const std::random_access_iterator_tag &, int *)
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
