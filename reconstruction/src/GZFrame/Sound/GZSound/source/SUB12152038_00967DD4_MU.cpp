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
#include "cRZCriticalSection.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSystemService.h"
#include "cISndChild.h"
#include "cISndEnvironment.h"
#include "cISndHandler.h"
#include "cISndListener.h"
#include "cISndMaster.h"
#include "cISndMixer.h"
#include "cRZTimer.h"
#include "cGZSndSys.h"

// Near misses of cGZSndSys (see w12_snd.cpp):
//  0x00966E8C EventCreate, 0x00966EDD CreateSound: the original keeps the new object's pointer in esi across
//    the QueryInterface call and releases it from there; every ref-wrapper shape reloads it from the stack.
//  0x00967DD4 RegisterTarget: the original builds the reference temporary first and selects the list afterwards
//    (cmp priority; push eax; jne ...); the compiler always selects the list first.
//  0x0096818B GetExtensionDefaultDataSourceClassIdMappingExtension, 0x0096B9CC SetPath: the original leaves out the cRZString destructor's vptr store (dead
//    store removed); here it is kept, everything else matches.

#pragma code_seg(".text$00967DD4")
bool cGZSndSys::RegisterTarget(cI5B34F0AF *target, uint32_t priority)
{
	cRZCriticalSectionHolder guard(lock88);
	if (soundsBusy)
	{
		if (priority == 0x14)
			pendingAddA.push_back(cRefA<cI5B34F0AF>(target));
		else
			pendingAddB.push_back(cRefA<cI5B34F0AF>(target));
	}
	else
	{
		UnregisterTarget(target);
		if (priority == 0x14)
			soundsA.push_back(cRefA<cI5B34F0AF>(target));
		else
			soundsB.push_back(cRefA<cI5B34F0AF>(target));
	}
	return true;
}
#pragma code_seg()
