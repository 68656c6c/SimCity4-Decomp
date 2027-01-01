// flags: o1
// NEAR MISSES (not matching; kept for reference)
// cHitChannel (named after the Mac build; interface 0x206077D2, vtable 0x00AD3FC0,
// constructor 0x0093FE12): a sound object with six interfaces: 0x206077D2
// (primary), 0x306077D2 (+4, 0x00AD3F78), 0x5B34F0AF (+8, 0x00AD3F64), a
// property store 0xFD584467 (+0xC, 0x00AD3F40), 0xAA11A64F (+0x10,
// 0x00AD3F30) and 0x09D002D2 (+0x14, 0x00AD3F1C). Most accessors get or set a
// property by ID through the store, or forward to the player object at +0x24.
// All names are inferred.
#include <list>
#include "cRZAutoRefCount.h"
#include <new>
#include "gzcom.h"
#include "cI206077D2.h"
#include "cI306077D2.h"
#include "cI5B34F0AF.h"
#include "cIAA11A64F.h"
#include "cI09D002D2.h"
#include "cIPropMap.h"
#include "cISndObject28.h"
#include "cISndPlayer.h"
#include "cHitChannel.h"

uint32_t SndPropertyIdFromIndex(uint32_t index);   // 0x009377C9

#pragma code_seg(".text$0093F781")
void cHitChannel::ClearRegisterVal(uint32_t id, bool)
{
	if (id <= 0xFF)
		SndPropertyIdFromIndex(id);
	cIPropMap *m = stores.front();
	m->Remove(id);
}

#pragma code_seg()
