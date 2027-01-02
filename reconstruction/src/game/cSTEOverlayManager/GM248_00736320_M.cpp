#include <new>
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736320")
// The loop of std::uninitialized_fill_n()
template <> cSTEOverlayManager::cOverlay *std::__uninitialized_fill_n(cSTEOverlayManager::cOverlay *first, unsigned int count, const cSTEOverlayManager::cOverlay &value, const std::__false_type &)
{
	cSTEOverlayManager::cOverlay *current = first;
	for (; count > 0; --count, ++current)
		new (current) cSTEOverlayManager::cOverlay(value);
	return current;
}
#pragma code_seg()
