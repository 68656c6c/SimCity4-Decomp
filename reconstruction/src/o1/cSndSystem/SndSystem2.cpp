// flags: o1
// cGZSndSys (class name from the Mac build; class ID 0xE41CE9FD, created by director
// 0xE9D3A40B, constructor 0x00968773, 0x128 bytes): the sound service 0x106077D2.
// It is a dispatcher: it holds lists of child objects (the sound backends) and
// forwards listener, environment and per-sound settings to them while keeping
// copies of the values itself. Six interfaces: the service 0x106077D2 (primary,
// vtable 0x00AD7180), cIGZSystemService (+4, 0x00AD714C), cIGZMessageTarget2
// (+8, 0x00AD713C), the listener 0x406077D2 (+0xC, 0x00AD7110), the
// environment 0x5B30E7B3 (+0x10, 0x00AD70DC) and 0xAB79E31C (+0x14,
// 0x00AD70C8). The other names are inferred.
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSystemService.h"
#include "cISndChild.h"
#include "cISndEnvironment.h"
#include "cISndHandler.h"
#include "cISndListener.h"
#include "cISndMaster.h"
#include "cISndMixer.h"
#include "cISndService.h"
#include "cRZCriticalSection.h"
#include "cGZSndSys.h"

#pragma code_seg(".text$00966723")
bool cGZSndSys::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 1)
		*out = this;
	else if (iid == 0x452294AA)
		*out = static_cast<cIGZMessageTarget2 *>(this);
	else if (iid == 0x106077D2)
		*out = this;
	else if (iid == 0x406077D2)
		*out = static_cast<cISndListener *>(this);
	else if (iid == 0x5B30E7B3)
		*out = static_cast<cISndEnvironment *>(this);
	else if (iid == 0x287FB697)
		*out = static_cast<cIGZSystemService *>(this);
	else if (iid == 0xAB79E31C)
		*out = static_cast<cISndMixer *>(this);
	else
		return false;
	AddRef();
	return true;
}

extern uint32_t gSndLastTime;   // 0x00B635FC

#pragma code_seg(".text$009666F4")
void SndTickUpdate(void *arg)
{
	cGZSndSys *sys = static_cast<cGZSndSys *>(arg);
	cRZTimer *t = *(cRZTimer **)((char *)sys + 0x58);
	uint32_t now = t->GetElapsedTime();
	uint32_t delta = now - gSndLastTime;
	if (now < gSndLastTime)
		delta = 0;
	sys->Update(delta);
	gSndLastTime = now;
}

#pragma code_seg()
