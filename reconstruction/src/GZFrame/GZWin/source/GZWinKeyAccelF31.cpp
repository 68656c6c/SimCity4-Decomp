// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cGZWinKeyAcceleratorF31.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- cGZWinKeyAccelerator (class 0x42E967BE, interface 0xE2C1B3C4; vtable 0xAE3770)
class cIGZMsgSrvF31 : public cIGZUnknown
{
public:
	virtual bool PostMsg(const cGZMessage *msg) = 0;   // slot 3 (name inferred)
};

struct cPairF31
{
	uint32_t first;
	cGZMessage second;
	cPairF31(const uint32_t &k, const cGZMessage &m);   // 0x0098427B
};
struct cInsRetF31
{
	void *it;
	bool ok;
	cInsRetF31() {}
};

typedef cRZSysServPtrGame<cIGZMsgSrvF31, 0xC1085722, 0x64063387> MsgSrvPtrF31;

#pragma code_seg(".text$009D5CEB")
bool cGZWinKeyAcceleratorF31::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xE2C1B3C4)
		goto ok;
	if (iid == 1)
	{
ok:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
