// flags: o2
// The DirectDraw graphics driver's base class (constructor 0x0098FDC0): the
// display mode at a position of the mode map. The class is declared only as far
// as this method needs; names inferred.
#include <map>
#include "gzcom.h"

class cGfxModeList_0098F0A0;
typedef std::map<uint32_t, cGfxModeList_0098F0A0 *> tGfxModeMap_0098F0A0;

class cGfxDriverBase_0098F0A0
{
public:
	cGfxModeList_0098F0A0 *GetModeList(uint32_t index);   // 0x0098F0A0 (slot 5)

	uint8_t pad_0x00[0x58];
	tGfxModeMap_0098F0A0 modes;   // +0x58
};

#pragma code_seg(".text$0098F0A0")
cGfxModeList_0098F0A0 *cGfxDriverBase_0098F0A0::GetModeList(uint32_t index)
{
	tGfxModeMap_0098F0A0::iterator it = modes.begin();
	for (uint32_t i = 0; i < index && it != modes.end(); ++i)
		++it;
	return it != modes.end() ? it->second : NULL;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
