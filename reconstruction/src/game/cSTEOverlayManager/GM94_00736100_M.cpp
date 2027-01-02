#include "cIGZMessage2.h"
#include "cSTEOverlayManager.h"

struct cPreferenceValues { char pad_0x00[0xbc]; int32_t field_0xbc; char pad_0xc0[0x1fc - 0xc0]; int32_t shadowDetail; };   // names of the types are ours
struct cDebugValues { char pad_0x00[0x37c]; bool field_0x37c; };
struct cPreferences { char pad_0x00[0x0c]; cDebugValues *debugValues; char pad_0x10[0x18 - 0x10]; cPreferenceValues *values; };
extern cPreferences *DAT_00b43cc4;

#pragma code_seg(".text$00736100")
bool cSTEOverlayManager::DoMessage(cIGZMessage2 *message)
{
	if (message->GetType() == 0xc9f775bb)
	{
		cPreferences *preferences = DAT_00b43cc4;
		shadowDetail = preferences->values->shadowDetail;
		field_0x1c = preferences->values->field_0xbc;
		field_0x20 = preferences->debugValues->field_0x37c;
	}
	return true;
}
#pragma code_seg()
