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
#include <new>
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

// a reference to a new object (constructor at 0x004F20C0), released at the end
struct cObjRef
{
	cObjRef(cIGZUnknown *obj);

	cIGZUnknown *p;
};

// Near misses of cGZSndSys (see w12_snd.cpp):
//  0x00966E8C EventCreate, 0x00966EDD CreateSound: the original keeps the new object's pointer in esi across
//    the QueryInterface call and releases it from there; every ref-wrapper shape reloads it from the stack.
//  0x00967DD4 RegisterTarget: the original builds the reference temporary first and selects the list afterwards
//    (cmp priority; push eax; jne ...); the compiler always selects the list first.
//  0x0096818B GetExtensionDefaultDataSourceClassIdMappingExtension, 0x0096B9CC SetPath: the original leaves out the cRZString destructor's vptr store (dead
//    store removed); here it is kept, everything else matches.

#pragma code_seg(".text$00966E8C")
bool cGZSndSys::EventCreate(uint32_t iid, void **out)
{
	cObjRef obj(static_cast<cISnd5B523BA4 *>(new cSndObj));
	cIGZUnknown *p = *(cIGZUnknown * volatile *)&obj.p;
	bool ok = p->QueryInterface(iid, out);
	p->Release();
	return ok;
}

#pragma code_seg(".text$00966EDD")
bool cGZSndSys::CreateSound(uint32_t id, uint32_t iid, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	new ((void *)&d) cObjRef(static_cast<cRZMessage2Standard *>(new cSndObj(id, a, b, c, d)));
	cIGZUnknown *p = *(cIGZUnknown * volatile *)&d;
	bool ok = p->QueryInterface(iid, out);
	p->Release();
	return ok;
}

#pragma code_seg()
