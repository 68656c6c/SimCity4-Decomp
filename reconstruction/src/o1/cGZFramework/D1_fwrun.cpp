// flags: o1
// cGZFramework, continued: copying the hook and service lists, calling the
// hooks, and the shutdown phases. Declarations as in GZFramework.cpp.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <list>
#include <vector>
#include <map>
#include <hash_map>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZApp.h"
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSystemService.h"
#include "cIGZCmdLine.h"
#include "cRZCmdLine.h"
#include "cRZCOMDllDirector.h"
#include "cRZCriticalSection.h"
#include "cGZFramework.h"
// (cRZAutoRefCount.h, with the copy constructor the original has)

// Smart pointer that releases a GZCOM interface when it goes out of scope.

class cIGZDebugStream;
class cIGZCmdLine;
class cIGZUnknownEnumerator;
class cRZExceptionNotification;

class cRZExceptionNotification : public cIGZUnknown
{
public:
	cRZExceptionNotification();   // 0x00892B08
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	uint32_t refCount;
};

class cIGZUnknownEnumerator : public cIGZUnknown
{
public:
	virtual void Enumerate(cIGZUnknown *object, cIGZUnknown *context, uint32_t iid) = 0;
};

// (reversePriority: lowest priority first; the copies are made by appending an
// empty pointer and assigning the service to it)

// MATCH 0087957A cGZFramework::sRun
#pragma code_seg(".text$0087957A")
bool cGZFramework::sRun()
{
	cIGZApp *app = mpFramework->Application();
	mpFramework->state = (FrameworkState)7;
	if (!app->GZRun())
		mpFramework->Run();
	return mnReturnCode == 0;
}
#pragma code_seg()
