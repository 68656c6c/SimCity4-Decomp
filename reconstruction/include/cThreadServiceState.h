#ifndef SC4_CTHREADSERVICESTATE_H
#define SC4_CTHREADSERVICESTATE_H

#include "cRZThreadObj.h"
#include "cRZCriticalSection.h"

class cThreadServiceState
{
public:
	cThreadServiceState();    // 0x00984FA0
	~cThreadServiceState();   // 0x00984FC4

	bool running;             // +0x00
	void *changeHandle;       // +0x04
	void *wakeEvent;          // +0x08
	cRZThreadObj thread;      // +0x0C
	bool stopRequested;       // +0x14
	cRZCriticalSection lock;  // +0x18
};

#endif
