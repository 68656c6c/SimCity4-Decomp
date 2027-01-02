#include <new>
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$007363D0")
// The loop of std::uninitialized_fill_n()
template <> cSTEOverlayManager::cDecal *std::__uninitialized_fill_n(cSTEOverlayManager::cDecal *first, unsigned int count, const cSTEOverlayManager::cDecal &value, const std::__false_type &)
{
	cSTEOverlayManager::cDecal *current = first;
	for (; count > 0; --count, ++current)
		new (current) cSTEOverlayManager::cDecal(value);
	return current;
}
#pragma code_seg()
