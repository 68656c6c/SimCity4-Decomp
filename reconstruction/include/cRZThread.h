#ifndef SC4_CRZTHREAD_H
#define SC4_CRZTHREAD_H

#include "gzcom.h"

struct ThreadPlatformData;
class cIGZThreadStartable;

typedef uint32_t (__stdcall *ThreadFunc)(void *);

class cRZThread
{
public:
	static void SleepCurrentThread(uint32_t microseconds);
	cRZThread();
	virtual uint32_t Release();
	virtual uint32_t Begin(ThreadFunc fn, void *arg);
	virtual uint32_t Begin(cIGZThreadStartable *startable);
	virtual void End(int32_t status);
	virtual void Suspend();
	virtual void Resume();
	virtual uint32_t Sleep(uint32_t us);
	virtual void Wake();
	virtual uint32_t Join(uint32_t us);
	virtual uint32_t GetPriority();
	virtual uint32_t SetPriority(int32_t p);
	virtual uint32_t IsValid();
	virtual bool SetThreadName(const char *name);
	virtual ~cRZThread();
	virtual uint32_t GetExitStatus(uint32_t *out);
	virtual uint32_t GetThreadId(uint32_t *out);
	virtual uint32_t GetThreadHandle(void *out);

	uint32_t SuspendCurrentThread();
	static uint32_t SetCurrentThreadPriority(int32_t p);
	static void GetCurrentThreadId(uint32_t *out);

protected:
	ThreadPlatformData *data;
};

#endif
