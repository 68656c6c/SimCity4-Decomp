// flags: o1
// cGZFramework: the application framework (system services, hooks, the tick
// and idle lists, standard streams, quitting). Interface order follows Scion;
// the field layout comes from the methods below.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <list>
#include <map>
#include <hash_map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZCriticalSection.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSystemService.h"
#include "cRZCOMDllDirector.h"

class cIGZApp;
class cIGZCOM;
class cIGZDebugStream;
class cIGZCmdLine;
class cIGZUnknownEnumerator;
class cRZCmdLine;
class cRZExceptionNotification;

#include <vector>
#include "cGZFramework.h"
#pragma code_seg(".text$0087A74B")
void cGZFramework::OnTick(uint32_t totalTickFrames)
{
	criticalSection.Lock();
	tServicesList::iterator itEnd = activeTickListeners.end();
	++pendingTickFrames;
	std::vector<cIGZSystemService *> listeners;
	isOnTickListLocked = true;
	for (tServicesList::iterator it = activeTickListeners.begin(); it != itEnd; ++it)
	{
		cIGZSystemService *s = *it;
		listeners.push_back(s);
	}
	isOnTickListLocked = false;
	criticalSection.Unlock();
	std::vector<cIGZSystemService *>::iterator l = listeners.begin();
	std::vector<cIGZSystemService *>::iterator lEnd = listeners.end();
	for (; l != lEnd; ++l)
		(*l)->OnTick(totalTickFrames);
	listeners.clear();
	if (pendingTickFrames == 1)
		removedTickListeners.clear();
	--pendingTickFrames;
}
#pragma code_seg()

