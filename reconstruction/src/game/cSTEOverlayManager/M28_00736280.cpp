#include <new>
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736280")
template <> void std::_Construct(cSTEOverlayManager::cDecal *place, const cSTEOverlayManager::cDecal &value)
{
	new (place) cSTEOverlayManager::cDecal(value);
}
#pragma code_seg()
