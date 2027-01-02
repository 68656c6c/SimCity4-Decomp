// flags: o1
// near miss: PostChangeMessage differs only in esi/edi swap (this vs message pointer)
// cGZThreadService (inferred name; clsid 0xE953DA68, interface 0xE953DA64,
// vtable 0x00ADA628, 0x30 bytes): a named background-thread service. The
// thread bookkeeping (running flag, stop request, wake-up event, the thread
// object and a lock) lives in a separate 0x20-byte state block (inferred name
// cThreadServiceState) at +0x2C. Slot meanings are partly unknown.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessage2.h"
#include "cIGZMessageServer2.h"
#include "cGZThreadService.h"
#include "cThreadServiceState.h"
#include "cRZMessage2Standard.h"

// cRZMessage2Standard: 0x009133DA
// cRZMessage2Standard: 0x009134D6
template <class T> class cRZAutoRefCountU
{
public:
	cRZAutoRefCountU(T *q);   // 0x004F20C0 (out of line; game code)
	T *p;
};
class cIGZMessageTarget2;
cIGZMessageServer2 *GetMessageServer2();   // 0x00913BC3

// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cIGZMessage2 *AddReference_009851F9(cIGZMessage2 *object)
{
	cRZAutoRefCountU<cIGZMessage2> reference(object);
	return reference.p;
}

#pragma code_seg(".text$009851F9")
bool cGZThreadService::PostChangeMessage()
{
	state->lock.Lock();
	cIGZMessageServer2 *server = GetMessageServer2();
	if (server)
	{
		cIGZMessage2Standard *standard = static_cast<cIGZMessage2Standard *>(AddReference_009851F9(new cRZMessage2Standard));
		standard->SetType(0x6AE76406);
		standard->SetData1(field28);
		standard->SetString(new cRZString(name, 0, (uint32_t)-1));
		if (owner.p)
			server->GeneralMessagePostToTarget(standard, reinterpret_cast<cIGZMessageTarget2 *>(owner.p));
		else
			server->MessagePost(standard, false);
		standard->Release();
	}
	state->lock.Unlock();
	return false;
}

#pragma code_seg()
