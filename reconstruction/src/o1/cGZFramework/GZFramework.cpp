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
#include "cIGZSystemService.h"
#include "cRZCOMDllDirector.h"
#include "cGZFramework.h"

class cIGZApp;
class cIGZCOM;
class cIGZDebugStream;
class cIGZCmdLine;
class cIGZUnknownEnumerator;
class cRZCmdLine;
class cRZExceptionNotification;

class cRZNullOStream : public cIGZOStream
{
public:
	cRZNullOStream();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Flush();
	virtual bool SetSint8(int8_t value);
	virtual bool SetUint8(uint8_t value);
	virtual bool SetSint16(int16_t value);
	virtual bool SetUint16(uint16_t value);
	virtual bool SetSint32(int32_t value);
	virtual bool SetUint32(uint32_t value);
	virtual bool SetSint64(int64_t value);
	virtual bool SetUint64(uint64_t value);
	virtual bool SetFloat32(float value);
	virtual bool SetFloat64(double value);
	virtual bool SetRZCharStr(const char *str);
	virtual bool SetGZStr(const cIGZString &str);
	virtual bool SetGZSerializable(const cIGZSerializable &object);
	virtual bool SetVoid(const void *data, uint32_t size);
	virtual bool GetError() const;
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();
private:
	uint8_t data[0x10 - 4];
};

class cRZNullIStream : public cIGZIStream
{
public:
	cRZNullIStream();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Skip(uint32_t size);
	virtual bool GetSint8(int8_t &value);
	virtual bool GetUint8(uint8_t &value);
	virtual bool GetSint16(int16_t &value);
	virtual bool GetUint16(uint16_t &value);
	virtual bool GetSint32(int32_t &value);
	virtual bool GetUint32(uint32_t &value);
	virtual bool GetSint64(int64_t &value);
	virtual bool GetUint64(uint64_t &value);
	virtual bool GetFloat32(float &value);
	virtual bool GetFloat64(double &value);
	virtual bool GetRZCharStr(char *str, uint32_t maxLength);
	virtual bool GetGZStr(cIGZString &str);
	virtual bool GetGZSerializable(cIGZSerializable &object);
	virtual bool GetVoid(void *data, uint32_t size);
	virtual bool GetError() const;
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();
private:
	uint8_t data[0x14 - 4];
};

// SetEnvironmentVariable() wrapper (0x0090FF9C)
bool RZSetEnvironmentVariable(const char *name, const char *value);

#pragma code_seg(".text$00879383")
uint32_t cGZFramework::Release()
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t result;
	if (refCount > 1)
		result = --refCount;
	else
		result = 0;
	return result;
}

#pragma code_seg(".text$008793F9")
cIGZCOM *cGZFramework::GetCOMObject()
{
	return reinterpret_cast<cIGZCOM *>(&com);
}

#pragma code_seg(".text$0087944F")
void cGZFramework::SetOnIdleInterval(int32_t idleFrameInterval)
{
	if (idleFrameInterval > 0)
		onIdleInterval = idleFrameInterval;
	else
		onIdleInterval = 1;
}

#pragma code_seg(".text$0087946C")
int32_t cGZFramework::GetOnIdleInterval() const
{
	return onIdleInterval;
}

#pragma code_seg(".text$00879473")
cIGZApp *cGZFramework::Application() const
{
	return mpApp;
}

#pragma code_seg(".text$00879480")
cIGZDebugStream *cGZFramework::GetDebugStream()
{
	return debugStream;
}

// DebugStream() is the same function
#pragma code_seg(".text$00879487")
cIGZDebugStream *cGZFramework::DefaultDebugStream()
{
	return GetDebugStream();
}

#pragma code_seg(".text$0087948C")
void cGZFramework::SetDebugLevel(int32_t level)
{
	debugLevel = level;
	char buffer[64];
	sprintf(buffer, "%d", level);
	RZSetEnvironmentVariable("GZFRAMEWORK_DEBUG_LEVEL", buffer);
}

#pragma code_seg(".text$008794BF")
void cGZFramework::SetDebugStream(cIGZDebugStream *newDebugStream)
{
	debugStream = newDebugStream;
}

#pragma code_seg(".text$0087950F")
bool cGZFramework::GetStream(int32_t streamNum, uint32_t iid, void **outPtr)
{
	bool result = false;
	cRZCriticalSectionHolder lock(criticalSection);
	if (outPtr)
	{
		switch (streamNum)
		{
		case 0:
			result = StdOut()->QueryInterface(iid, outPtr);
			break;
		case 1:
			result = StdErr()->QueryInterface(iid, outPtr);
			break;
		case 2:
			result = StdIn()->QueryInterface(iid, outPtr);
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$0087963D")
void cGZFramework::Quit(int code)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (inMainLoop)
	{
		hasQuit = true;
		exitCode = code;
	}
	else
		PostQuitMessage(code);
}

#pragma code_seg(".text$00879685")
void cGZFramework::ReportException(const char *exceptionReport)
{
	if (!exceptionReport)
		exceptionReport = "??? Unknown exception ???";
	ToggleTick(false);
	MessageBoxA(NULL, exceptionReport, "Exception encountered", MB_ICONEXCLAMATION);
	ToggleTick(true);
}

#pragma code_seg(".text$008796BD")
cIGZOStream *cGZFramework::StdOut()
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!stdOut)
		stdOut = new cRZNullOStream;
	return stdOut;
}

#pragma code_seg(".text$0087970D")
cIGZOStream *cGZFramework::StdErr()
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!stdErr)
		stdErr = new cRZNullOStream;
	return stdErr;
}

#pragma code_seg(".text$0087975D")
cIGZIStream *cGZFramework::StdIn()
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!stdIn)
		stdIn = new cRZNullIStream;
	return stdIn;
}

#pragma code_seg(".text$0087A610")
void cGZFramework::AbortiveQuit(int code)
{
	OutputDebugStringA("cGZFrameWork::AbortiveQuit()\n");
	ShutdownFramework();
	OutputDebugStringA("cGZFrameWork::AbortiveQuit(): Calling exit().\n");
	exit(code);
}

// the same function serves other classes with the field at +0x138
#pragma code_seg(".text$00949B2B")
int cGZFramework::GetDebugLevel() const
{
	return debugLevel;
}

#pragma code_seg(".text$00949B32")
cIGZExceptionNotification *cGZFramework::ExceptionNotificationObj() const
{
	return reinterpret_cast<cIGZExceptionNotification *>(exceptionNotification);
}

#pragma code_seg(".text$008798AA")
bool cGZFramework::RemoveHook(cIGZFrameworkHooks *hook)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool result = false;
	if (!isHookListLocked)
	{
		tHooksList::iterator it = std::find(hooks.begin(), hooks.end(), static_cast<const cIGZFrameworkHooks *>(hook));
		if (it != hooks.end())
		{
			hooks.erase(it);
			result = true;
		}
	}
	return result;
}

#pragma code_seg(".text$0087A0AC")
bool cGZFramework::GetSystemService(uint32_t serviceId, uint32_t iid, void **outPtr)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool result = false;
	tServicesIdMap::iterator it = servicesById.find(serviceId);
	isServiceIdMapLocked = true;
	if (it != servicesById.end())
		result = (*it).second->QueryInterface(iid, outPtr);
	isServiceIdMapLocked = false;
	return result;
}

#pragma code_seg(".text$00879922")
bool cGZFramework::ClearHooks()
{
	cRZCriticalSectionHolder lock(criticalSection);
	hooks.clear();
	return true;
}

#pragma code_seg(".text$00879BB9")
bool cGZFramework::AddToTick(cIGZSystemService *service)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool result;
	if (!isOnTickListLocked)
	{
		int32_t priority = service->GetServiceTickPriority();
		uint32_t id = service->GetServiceID();
		tServicesList::iterator it = activeTickListeners.begin();
		tServicesList::iterator itEnd = activeTickListeners.end();
		bool exists = false;
		while (it != itEnd)
		{
			tServicesList::iterator next = it;
			++next;
			cIGZSystemService *listener = *it;
			if (id == listener->GetServiceID())
			{
				exists = true;
				break;
			}
			if (priority > listener->GetServiceTickPriority())
				break;
			it = next;
		}
		if (!exists)
		{
			cRZAutoRefCount<cIGZSystemService> ref(service);
			activeTickListeners.insert(it, ref);
		}
		result = true;
	}
	else
		result = false;
	return result;
}

#pragma code_seg(".text$00879C6C")
bool cGZFramework::RemoveFromTick(cIGZSystemService *service)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!isOnTickListLocked)
	{
		if (pendingTickFrames > 0)
		{
			removedTickListeners.push_back(cRZAutoRefCount<cIGZSystemService>());
			removedTickListeners.back() = service;
		}
		tServicesList::iterator it = std::find(activeTickListeners.begin(), activeTickListeners.end(),
		                                       static_cast<const cIGZSystemService *>(service));
		if (it != activeTickListeners.end())
		{
			activeTickListeners.erase(it);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$00879DB3")
bool cGZFramework::RemoveFromOnIdle(cIGZSystemService *service)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!isOnIdleListLocked)
	{
		if (pendingIdleFrames > 0)
		{
			removedIdleListeners.push_back(cRZAutoRefCount<cIGZSystemService>());
			removedIdleListeners.back() = service;
		}
		tServicesList::iterator it = std::find(activeIdleListeners.begin(), activeIdleListeners.end(),
		                                       static_cast<const cIGZSystemService *>(service));
		if (it != activeIdleListeners.end())
		{
			activeIdleListeners.erase(it);
			return true;
		}
	}
	return false;
}

#pragma code_seg()
