#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZLua5Thread.h"
#include "cFPUGuard.h"
#include "cIGZLua5.h"

extern "C" {
void lua_remove(lua_State *L, int idx);
void lua_insert(lua_State *L, int idx);
void lua_pushlstring(lua_State *L, const char *s, size_t l);
void lua_rawget(lua_State *L, int idx);
int lua_pcall(lua_State *L, int nargs, int nresults, int errfunc);
}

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
	void ReportError(int32_t status, const char *message)
	{
		cIGZLua5 *host = GetLua();
		if (host)
		{
			cIGZLua5::ErrorReporterCallback reporter = host->GetErrorReporter();
			if (reporter)
				reporter(this, status, message);
		}
	}

protected:
	int32_t id;                      // 0x0c
	lua_State *context;              // 0x10
	cRZAutoRefCount<cIGZLua5> lua;   // 0x14
	void *userContext;               // 0x18
};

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
