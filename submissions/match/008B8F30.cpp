#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZLua5Thread.h"

extern "C" {
void lua_remove(lua_State *L, int idx);
void lua_insert(lua_State *L, int idx);
void lua_pushlstring(lua_State *L, const char *s, size_t l);
void lua_rawget(lua_State *L, int idx);
int lua_pcall(lua_State *L, int nargs, int nresults, int errfunc);
}

int FPUGetPrecision();       // 0x00892A0A
void FPUSetPrecision(int p); // 0x008929E0

// scoped switch of the x87 precision control (name inferred)
struct cFPUGuard
{
	cFPUGuard() : prev(FPUGetPrecision()), changed(prev == 0)
	{
		if (changed)
			FPUSetPrecision(1);
	}
	~cFPUGuard()
	{
		if (changed)
			FPUSetPrecision(prev);
	}
	int prev;
	bool changed;
};

typedef void (*LuaErrorReporter)(cIGZLua5Thread *thread, int32_t status, const char *message);

class cIGZLua5 : public cIGZUnknown
{
public:
	virtual cIGZLua5Thread *AsIGZLua5Thread() = 0;   // slot 3
	virtual bool Open(int32_t libraries) = 0;
	virtual bool Close() = 0;
	virtual bool CreateThread(cIGZLua5Thread **thread, int32_t id, uint32_t iid) = 0;
	virtual bool DestroyThread(int32_t id) = 0;
	virtual int32_t ResumeThread(int32_t id, int32_t argumentCount, int32_t *status) = 0;
	virtual cIGZLua5Thread *GetThread(int32_t id) = 0;
	virtual int32_t GetGCCount() = 0;
	virtual int32_t GetGCThreshold() = 0;
	virtual void SetGCThreshold(int32_t threshold) = 0;
	virtual void SetErrorReporter(LuaErrorReporter reporter, bool all) = 0;
	virtual LuaErrorReporter GetErrorReporter() = 0;   // slot 14
};

// first base of cGZLua5Thread: 8 bytes, vtable 0x00AC9144
class cRZBaseUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cRZBaseUnknown();
protected:
	uint32_t refCount;
};

class cGZLua5Thread : public cRZBaseUnknown, public cIGZLua5Thread
{
public:
	virtual int32_t CallProtected(int32_t argumentCount, int32_t resultCount, int32_t errorFunctionIndex, bool popErrorString);
	void ReportError(int32_t status, const char *message);

protected:
	int32_t id;                      // 0x0c
	lua_State *context;              // 0x10
	cRZAutoRefCount<cIGZLua5> lua;   // 0x14
	void *userContext;               // 0x18
};

__forceinline void cGZLua5Thread::ReportError(int32_t status, const char *message)
{
	cIGZLua5 *host = GetLua();
	if (host)
	{
		LuaErrorReporter reporter = host->GetErrorReporter();
		if (reporter)
			reporter(this, status, message);
	}
}
#pragma code_seg(".text$008B8F30")
int32_t cGZLua5Thread::CallProtected(int32_t argumentCount, int32_t resultCount, int32_t errorFunctionIndex, bool popErrorString)
{
	cFPUGuard guard;
	GetTop();
	int32_t status;
	if (errorFunctionIndex == 0 && lua && lua->GetErrorReporter())
	{
		int32_t base = GetTop() - argumentCount;
		lua_pushlstring(context, "_TRACEBACK", 10);
		lua_rawget(context, -10001);
		lua_insert(context, base);
		status = lua_pcall(context, argumentCount, resultCount, base);
		lua_remove(context, base);
	}
	else
		status = lua_pcall(context, argumentCount, resultCount, errorFunctionIndex);
	if (status)
	{
		ReportError(status, ToString(-1));
		if (popErrorString)
			Pop(1);
	}
	return status;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
