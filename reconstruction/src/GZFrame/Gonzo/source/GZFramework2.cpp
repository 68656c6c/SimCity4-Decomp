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
#include "cIGZIStream.h"
#include "cIGZSystemService.h"
#include "cRZCOMDllDirector.h"
#include "cIGZCmdLine.h"
#include "cIGZOStream.h"
#include "cGZFramework.h"
// (cRZAutoRefCount.h, with the copy constructor the original has)

// Smart pointer that releases a GZCOM interface when it goes out of scope.

class cIGZDebugStream;
class cIGZCmdLine;
class cIGZUnknownEnumerator;
class cRZCmdLine;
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

class cRZCmdLine : public cIGZCmdLine
{
protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

// puts the module's path into the command line as its first argument
// (0x0091479D; name not known)
void RZSetCommandLineModulePath(cIGZCmdLine &cmdLine, const cIGZString *modulePath);

class cIGZUnknownEnumerator : public cIGZUnknown
{
public:
	virtual void Enumerate(cIGZUnknown *object, cIGZUnknown *context, uint32_t iid) = 0;
};

// (reversePriority: lowest priority first; the copies are made by appending an
// empty pointer and assigning the service to it)
#pragma code_seg(".text$00879ACE")
void cGZFramework::MakeSystemServiceListCopy(tServicesList &dest, bool reversePriority)
{
	cRZCriticalSectionHolder lock(criticalSection);
	isServicePriorityMapLocked = true;

	if (reversePriority)
	{
		tServicesPriorityMap::iterator end = servicesByPriority.end();
		for (tServicesPriorityMap::iterator it = servicesByPriority.begin(); it != end; ++it)
		{
			cIGZSystemService *service = it->second;
			dest.push_back(cRZAutoRefCount<cIGZSystemService>());
			dest.back() = service;
		}
	}
	else
	{
		tServicesPriorityMap::reverse_iterator it = servicesByPriority.rbegin();
		tServicesPriorityMap::reverse_iterator end = servicesByPriority.rend();
		for (; it != end; ++it)
		{
			cIGZSystemService *service = it->second;
			dest.push_back(cRZAutoRefCount<cIGZSystemService>());
			dest.back() = service;
		}
	}

	isServicePriorityMapLocked = false;
}

#pragma code_seg(".text$0087A178")
void cGZFramework::MakeHookListCopy(tHooksList &dest)
{
	cRZCriticalSectionHolder lock(criticalSection);
	isHookListLocked = true;

	tHooksList::iterator end = hooks.end();
	for (tHooksList::iterator it = hooks.begin(); it != end; ++it)
	{
		cIGZFrameworkHooks *hook = *it;
		dest.push_back(cRZAutoRefCount<cIGZFrameworkHooks>());
		dest.back() = hook;
	}

	isHookListLocked = false;
}

#define HOOK_CALLER(name, method) \
	bool cGZFramework::name() \
	{ \
		if (!isHookListLocked) \
		{ \
			tHooksList copiedHooks; \
			MakeHookListCopy(copiedHooks); \
			for (tHooksList::iterator it = copiedHooks.begin(); it != copiedHooks.end(); ++it) \
			{ \
				cIGZFrameworkHooks *hook = *it; \
				hook->method(); \
			} \
			return true; \
		} \
		return false; \
	}

#pragma code_seg(".text$0087A286")
HOOK_CALLER(HookPreFrameworkInit, PreFrameworkInit)

#pragma code_seg(".text$0087A2D6")
HOOK_CALLER(HookPreAppInit, PreAppInit)

#pragma code_seg(".text$0087A326")
HOOK_CALLER(HookPostAppInit, PostAppInit)

#pragma code_seg(".text$0087A376")
HOOK_CALLER(HookPreAppShutdown, PreAppShutdown)

#pragma code_seg(".text$0087A3C6")
HOOK_CALLER(HookPostAppShutdown, PostAppShutdown)

#pragma code_seg(".text$0087A416")
HOOK_CALLER(HookPostSystemServiceShutdown, PostSystemServiceShutdown)

// (GZFramework.cpp calls this one ShutdownFramework)
#pragma code_seg(".text$0087A466")
HOOK_CALLER(HookAbortiveQuit, AbortiveQuit)

// services with priority -3,000,000 or lower
#pragma code_seg(".text$0087A4B6")
bool cGZFramework::PreAppShutdown()
{
	bool result = true;
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, true);

	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		if (service->GetServicePriority() >= -2999999)
			break;
		if (service->Shutdown())
			service->SetServiceRunning(false);
		else
			result = false;
	}
	return result;
}

// services with priority from -2,999,999 to -2,000,000
#pragma code_seg(".text$0087A527")
bool cGZFramework::AppShutdown()
{
	bool result = true;
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, true);

	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		int32_t priority = service->GetServicePriority();
		if (priority >= -2999999)
		{
			if (priority > -2000000)
				break;
			if (service->Shutdown())
				service->SetServiceRunning(false);
			else
				result = false;
		}
	}
	return result;
}

// services with priority above -2,000,000
#pragma code_seg(".text$0087A59F")
bool cGZFramework::PostAppShutdown()
{
	bool result = true;
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, true);

	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		if (service->GetServicePriority() > -2000000)
		{
			if (service->Shutdown())
				service->SetServiceRunning(false);
			else
				result = false;
		}
	}
	return result;
}

// services with priority above -2,000,000, after adding the application
// itself as a system service
#pragma code_seg(".text$00879F15")
bool cGZFramework::PreAppInit()
{
	cRZAutoRefCount<cIGZSystemService> appService;
	cIGZApp *app = Application();
	app->QueryInterface(0x287FB697, appService.AsPPVoid());  // GZIID_cIGZSystemService
	AddSystemService(appService);

	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, false);
	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		if (service->GetServicePriority() <= -2000000)
			break;
		if (service->Init())
			service->SetServiceRunning(true);
	}
	return true;
}

// services with priority from -2,000,000 down to -2,999,999; a service that
// is the application failing to start stops it (0x66: GZIID_cIGZApp)
#pragma code_seg(".text$00879FBC")
bool cGZFramework::AppInit()
{
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, false);
	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		int32_t priority = service->GetServicePriority();
		if (priority <= -2000000)
		{
			if (priority < -2999999)
				break;
			if (service->Init())
				service->SetServiceRunning(true);
			else
			{
				cIGZApp *app;
				if (service->QueryInterface(0x66, (void **)&app))
				{
					app->Release();
					return false;
				}
			}
		}
	}
	return true;
}

// services with priority -3,000,000 or lower
#pragma code_seg(".text$0087A046")
bool cGZFramework::PostAppInit()
{
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, false);
	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZSystemService *service = *it;
		if (service->GetServicePriority() < -2999999 && service->Init())
			service->SetServiceRunning(true);
	}
	return true;
}

#pragma code_seg(".text$0087A106")
bool cGZFramework::EnumSystemServices(void *enumerator, cIGZUnknown *context, uint32_t iid)
{
	tServicesList copiedServices;
	MakeSystemServiceListCopy(copiedServices, false);
	for (tServicesList::iterator it = copiedServices.begin(); it != copiedServices.end(); ++it)
	{
		cIGZUnknown *object = NULL;
		if ((*it)->QueryInterface(1, (void **)&object))
		{
			static_cast<cIGZUnknownEnumerator *>(enumerator)->Enumerate(object, context, iid);
			object->Release();
		}
	}
	return true;
}

// (name not known: releases the application and the framework objects)
#pragma code_seg(".text$008794CC")
void cGZFramework::sReleaseStatics()
{
	if (mpApp)
	{
		mpApp->Release();
		mpApp = NULL;
	}
	if (mpFramework)
	{
		mpFramework->Release();
		mpFramework = NULL;
	}
	if (mpSavedFramework)
	{
		mpSavedFramework->Release();
		mpSavedFramework = NULL;
	}
}

// the message loop: runs until a WM_QUIT, or until the framework has quit
// while in the main loop
#pragma code_seg(".text$008795BD")
void cGZFramework::Run()
{
	MSG msg;
	do
	{
		if (!ticksEnabled)
			WaitMessage();
		while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				mnReturnCode = msg.wParam;
				return;
			}
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}
		if (ticksEnabled)
			OnIdle();
	} while (!inMainLoop || !hasQuit);
	mnReturnCode = exitCode;
}

// (name not known)
#pragma code_seg(".text$0087AA81")
bool cGZFramework::ClearSystemServices()
{
	cRZCriticalSectionHolder lock(criticalSection);
	activeIdleListeners.clear();
	removedIdleListeners.clear();
	activeTickListeners.clear();
	removedTickListeners.clear();
	servicesById.clear();
	while (servicesByPriority.size() != 0)
		servicesByPriority.erase(servicesByPriority.begin());
	return true;
}

// (returns whether the exit code is 0; the states are FrameworkState values)
#pragma code_seg(".text$0087AB07")
bool cGZFramework::sShutdown()
{
	cIGZApp *app = mpFramework->Application();
	mpFramework->state = (FrameworkState)8;
	mpFramework->state = (FrameworkState)9;
	mpFramework->state = (FrameworkState)10;
	mpFramework->HookPreAppShutdown();
	app->PreFrameWorkShutdown();
	mpFramework->PreAppShutdown();
	mpFramework->state = (FrameworkState)11;
	mpFramework->AppShutdown();
	mpFramework->HookPostAppShutdown();
	mpFramework->state = (FrameworkState)12;
	mpFramework->PostAppShutdown();
	mpFramework->ToggleTick(false);
	mpFramework->HookPostSystemServiceShutdown();
	mpFramework->ClearSystemServices();
	mpFramework->ClearHooks();
	mpFramework->ShutdownCOM();
	mpFramework->state = (FrameworkState)13;
	mpFramework->state = (FrameworkState)14;
	sReleaseStatics();
	mpFramework = NULL;
	mpSavedFramework = NULL;
	return mnReturnCode == 0;
}

#pragma code_seg(".text$00879D21")
bool cGZFramework::AddToOnIdle(cIGZSystemService *service)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!isOnIdleListLocked)
	{
		tServicesList::iterator it = std::find(activeIdleListeners.begin(), activeIdleListeners.end(),
		                                       static_cast<const cIGZSystemService *>(service));
		if (it == activeIdleListeners.end())
		{
			activeIdleListeners.push_back(cRZAutoRefCount<cIGZSystemService>());
			activeIdleListeners.back() = service;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$0087A1F4")
bool cGZFramework::AddHook(cIGZFrameworkHooks *hook)
{
	cRZCriticalSectionHolder lock(criticalSection);
	if (!isHookListLocked)
	{
		tHooksList::iterator it = std::find(hooks.begin(), hooks.end(), static_cast<const cIGZFrameworkHooks *>(hook));
		if (it == hooks.end())
		{
			hooks.push_back(cRZAutoRefCount<cIGZFrameworkHooks>());
			hooks.back() = hook;
			return true;
		}
	}
	return false;
}

// (0xC51B11CB: GZIID_cIGZOStream, 0x051B11BD: GZIID_cIGZIStream)
#pragma code_seg(".text$008797AD")
bool cGZFramework::SetStream(int32_t streamNum, cIGZUnknown *stream)
{
	bool result = false;
	cRZCriticalSectionHolder lock(criticalSection);
	switch (streamNum)
	{
	case 0:
		if (stream)
		{
			stdOut = NULL;
			result = stream->QueryInterface(0xC51B11CB, (void **)&stdOut);
		}
		else
		{
			stdOut = NULL;
			result = true;
		}
		break;
	case 1:
		if (stream)
		{
			stdErr = NULL;
			result = stream->QueryInterface(0xC51B11CB, (void **)&stdErr);
		}
		else
		{
			stdErr = NULL;
			result = true;
		}
		break;
	case 2:
		if (stream)
		{
			stdIn = NULL;
			result = stream->QueryInterface(0x051B11BD, (void **)&stdIn);
		}
		else
		{
			stdIn = NULL;
			result = true;
		}
		break;
	}
	return result;
}

#pragma code_seg(".text$0087AC3C")
bool cGZFramework::AddSystemService(cIGZSystemService *service)
{
	if (!isServicePriorityMapLocked && !isServiceIdMapLocked && service)
	{
		cRZCriticalSectionHolder lock(criticalSection);
		int32_t priority = service->GetServicePriority();
		uint32_t id = service->GetServiceID();
		if (servicesById.find(id) == servicesById.end())
		{
			tServicesPriorityMap::value_type priorityEntry(priority, cRZAutoRefCount<cIGZSystemService>());
			servicesByPriority.insert(priorityEntry)->second = service;
			tServicesIdMap::value_type idEntry(id, cRZAutoRefCount<cIGZSystemService>());
			servicesById.insert(idEntry).first->second = service;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$008793FD")
void cGZFramework::ShutdownCOM()
{
	cRZCriticalSectionHolder lock(criticalSection);
	reinterpret_cast<cIGZCOM *>(&com)->RealShutdown();
}

#pragma code_seg(".text$0087AEE1")
void cGZFramework::SetCommandLine(const cRZCmdLine &newCmdLine)
{
	cRZCriticalSectionHolder lock(criticalSection);
	reinterpret_cast<cRZCmdLine &>(cmdLine) = newCmdLine;
}

// (inMainLoop: the caller runs the message loop itself; the states are
// FrameworkState values)
#pragma code_seg(".text$0087AF13")
bool cGZFramework::sInit(const cRZCmdLine &cmdLine, bool inMainLoop)
{
	mpFramework->state = (FrameworkState)0;
	mpFramework->SetCommandLine(cmdLine);
	RZSetCommandLineModulePath(reinterpret_cast<cRZCmdLine &>(mpFramework->cmdLine), NULL);
	mpFramework->inMainLoop = inMainLoop;

	cIGZCOM *com = mpFramework->GetCOMObject();
	if (com->RealInit())
		com->SetServiceRunning(true);
	cIGZSystemService *comService = NULL;
	if (com->QueryInterface(0x287FB697, (void **)&comService))  // GZIID_cIGZSystemService
	{
		mpFramework->AddSystemService(comService);
		comService->Release();
		comService = NULL;
	}

	mpApp->AddApplicationServicesHere();
	mpApp->AddCOMDirectorsHere();
	mpApp->AddDynamicLibrariesHere();
	mpFramework->state = (FrameworkState)1;
	if (!mpApp->PreFrameWorkInit())
	{
		com->RealShutdown();
		mnReturnCode = -1;
		return false;
	}

	mpFramework->HookPreFrameworkInit();
	mpFramework->state = (FrameworkState)2;
	mpFramework->state = (FrameworkState)3;
	mpFramework->PreAppInit();
	mpFramework->HookPreAppInit();
	mpFramework->state = (FrameworkState)4;
	if (!mpFramework->AppInit())
	{
		mnReturnCode = -1;
		return false;
	}

	mpFramework->ToggleTick(true);
	mpFramework->state = (FrameworkState)5;
	mpFramework->PostAppInit();
	mpFramework->state = (FrameworkState)6;
	mpApp->PostFrameWorkInit();
	mpFramework->HookPostAppInit();
	return mnReturnCode == 0;
}

// (the services and hooks lists, maps and the critical section are built by
// their own constructors; ticks start disabled, the idle interval is 4 and
// the debug level 2)
#pragma code_seg(".text$0087AD42")
cGZFramework::cGZFramework()
	: refCount(0), ticksEnabled(false), onIdleInterval(4), totalTickFrames(0), totalIdleFrames(0),
	  isInstall(false), state((FrameworkState)0), isServicePriorityMapLocked(0), isServiceIdMapLocked(0),
	  isOnIdleListLocked(0), isOnTickListLocked(0), isHookListLocked(0), pendingIdleFrames(0),
	  pendingTickFrames(0), debugStream(NULL), debugLevel(2), exceptionNotification(NULL),
	  hasQuit(false), windowsInstance(NULL), mainHwnd(NULL)
{
	windowsInstance = GetModuleHandleA(NULL);
	exceptionNotification = new cRZExceptionNotification;
	exceptionNotification->AddRef();
}

#pragma code_seg(".text$0087A693")
cGZFramework::~cGZFramework()
{
	if (exceptionNotification)
		exceptionNotification->Release();
}

#pragma code_seg()
