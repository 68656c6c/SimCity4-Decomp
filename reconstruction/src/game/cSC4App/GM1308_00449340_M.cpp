// 00449C70
// near misses for cSC4App (see w26_app1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cGZAppBase.h"
#include "cIGZWinMessageTarget.h"
#include "cISC4App.h"
#include "cSC4App.h"

class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; class SC4String; struct SC4VideoPreferences;
template <typename T> class cRZAutoRefCount;

// Field offsets in the cISC4App-override functions are relative to the cISC4App subobject
// (full object + 0xC); the compiler adjusts them: AT is written in that frame.

// cSC4App: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget (+8),
// cISC4App (+0xC, 0xA86AF0), cGZApp (+0x10).

#pragma code_seg(".text$00449340")
void cSC4App::GainLoseFocus(bool b)
{
	if (mFullPauseEnabled)
	{
		bool p = !b;
		if (mFlag5D1 != p)
			FullGamePause(p);
	}
}

#pragma code_seg()












