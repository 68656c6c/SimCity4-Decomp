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
#include "cRZCriticalSection.h"
#include "cRZAutoRefCount.h"
#include "cIGZApp.h"
#include "cIGZCOM.h"
#include "cIGZFramework.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSystemService.h"
#include "cRZCOMDllDirector.h"
#include "cGZFramework.h"
// (cRZAutoRefCount.h, with the copy constructor the original has)

// Smart pointer that releases a GZCOM interface when it goes out of scope.

class cIGZDebugStream;
class cIGZCmdLine;
class cIGZUnknownEnumerator;
class cIGZCmdLine_00000001;
class cIGZExceptionNotification;

class cIGZExceptionNotification : public cIGZUnknown
{
public:
	cIGZExceptionNotification();   // 0x00892B08
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
private:
	uint32_t refCount;
};

// (the copy assignment is the implicit one, out of line at 0x0087AEA8)
class cIGZCmdLine : public cIGZUnknown
{
};

class cIGZCmdLine_00000001 : public cIGZCmdLine
{
protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

class cIGZUnknownEnumerator : public cIGZUnknown
{
public:
	virtual void Enumerate(cIGZUnknown *object, cIGZUnknown *context, uint32_t iid) = 0;
};

// (reversePriority: lowest priority first; the copies are made by appending an
// empty pointer and assigning the service to it)

#pragma code_seg(".text$0087A90E")
bool cGZFramework::RemoveSystemService(cIGZSystemService *service)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!isServicePriorityMapLocked && !isServiceIdMapLocked)
	{
		tServicesList::iterator it = std::find(activeIdleListeners.begin(), activeIdleListeners.end(),
		                                       cRZAutoRefCount<cIGZSystemService>(service));
		if (it != activeIdleListeners.end())
			activeIdleListeners.erase(it);
		tServicesList::iterator jt = std::find(activeTickListeners.begin(), activeTickListeners.end(),
		               cRZAutoRefCount<cIGZSystemService>(service));
		
		if (jt != activeTickListeners.end())
			activeTickListeners.erase(jt);

		isServicePriorityMapLocked = true;
		for (tServicesPriorityMap::iterator pit = servicesByPriority.begin(); pit != servicesByPriority.end(); ++pit)
		{
			if (pit->second == service)
			{
				servicesByPriority.erase(pit);
				break;
			}
		}
		isServicePriorityMapLocked = false;

		isServiceIdMapLocked = true;
		for (tServicesIdMap::iterator iit = servicesById.begin(); iit != servicesById.end(); ++iit)
		{
			if (iit->second == service)
			{
				servicesById.erase(iit);
				break;
			}
		}
		isServiceIdMapLocked = false;
		return true;
	}
	return false;
}

