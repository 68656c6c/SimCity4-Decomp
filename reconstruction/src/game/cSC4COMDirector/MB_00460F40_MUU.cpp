// The game's master COM director (director ID 0x63CC0AF8; name inferred): it
// hands every module's director to the framework's director (starting some
// of them at once) and registers the class factories of the game itself.
#include "GZCOMDirectorSupport.h"

class cSC4COMDirector_00460F40_00460F40 : public cRZCOMDllDirector
{
public:
	cSC4COMDirector_00460F40_00460F40();
	virtual uint32_t GetDirectorID() const;
};


#pragma code_seg(".text$00460F40")
uint32_t cSC4COMDirector_00460F40_00460F40::GetDirectorID() const
{
	return 0x63CC0AF8;
}

#pragma code_seg()
