// flags: o1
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
#include "cGZThreadService.h"
#include "cRZThreadObj.h"
#include "cThreadServiceState.h"

extern "C" __declspec(dllimport) void *__stdcall FindFirstChangeNotificationA(const char *path, int subtree, uint32_t filter);
extern "C" __declspec(dllimport) int __stdcall FindNextChangeNotification(void *handle);
extern "C" __declspec(dllimport) int __stdcall FindCloseChangeNotification(void *handle);
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *attributes, int manualReset, int initialState, const char *name);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForMultipleObjects(uint32_t count, void *const *handles, int waitAll, uint32_t milliseconds);

#pragma code_seg(".text$009852AF")
unsigned __stdcall cGZThreadService::ThreadMain(void *arg)
{
	cGZThreadService *service = static_cast<cGZThreadService *>(arg);
	cThreadServiceState *st = service->state;
	uint32_t flags = service->Slot3();
	bool oneShot = ((flags >> 1) & 1) != 0;
	int subtree = flags & 1;
	uint32_t bits = service->Slot13();
	uint32_t filter = 0;
	int result = -1;
	cRZString path;
	if (bits & 1)
		filter = 1;
	if (bits & 2)
		filter |= 2;
	if (bits & 4)
		filter |= 4;
	if (bits & 8)
		filter |= 8;
	if (bits & 0x10)
		filter |= 0x10;
	if (bits & 0x20)
		filter |= 0x100;
	service->GetName(path);
	if (bits != 0 && !path.empty())
	{
		void *found = FindFirstChangeNotificationA(path.c_str(), subtree, filter);
		void **handles = &st->changeHandle;
		*handles = found;
		if (found != (void *)-1)
		{
			if (!st->stopRequested)
			{
				if (st->wakeEvent == 0)
					st->wakeEvent = CreateEventA(0, 1, 0, 0);
				if (WaitForMultipleObjects(2, handles, 0, (uint32_t)-1) == 0)
				{
					service->PostChangeMessage();
					if (!oneShot)
					{
						while (!st->stopRequested)
						{
							if (!FindNextChangeNotification(*handles))
								break;
							if (WaitForMultipleObjects(2, handles, 0, (uint32_t)-1) != 0)
								break;
							service->PostChangeMessage();
						}
					}
				}
			}
			if (*handles)
			{
				FindCloseChangeNotification(*handles);
				*handles = 0;
			}
			if (st->wakeEvent)
			{
				CloseHandle(st->wakeEvent);
				st->wakeEvent = 0;
			}
			result = 0;
		}
	}
	st->running = false;
	return result;
}

#pragma code_seg()
