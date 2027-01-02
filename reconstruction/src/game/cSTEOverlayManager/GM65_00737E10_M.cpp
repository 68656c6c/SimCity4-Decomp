#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00737E10")
template <> void std::__destroy_aux(cSTEOverlayManager::cOverlay *first, cSTEOverlayManager::cOverlay *last, const std::__false_type &)
{
	for (; first != last; ++first)
		first->~cOverlay();
}
#pragma code_seg()
