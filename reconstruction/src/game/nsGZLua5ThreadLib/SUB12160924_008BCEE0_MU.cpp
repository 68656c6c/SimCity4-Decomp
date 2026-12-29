#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cRZAutoRefCount.h"

struct sLuaGlobal_008BCEE0;
struct lua_State_008BCEE0 { char pad0[0x10]; sLuaGlobal_008BCEE0 *l_G; char pad1[0x2e - 0x14]; unsigned short nCcalls; };
struct sLuaGlobal_008BCEE0 { char pad[0x50]; lua_State_008BCEE0 *mainthread; };
typedef int (*lua_CFunction)(lua_State_008BCEE0 *L);
extern "C" {
void lua_pushnil_008BCEE0(lua_State_008BCEE0 *L);
void lua_pushlightuserdata_008BCEE0(lua_State_008BCEE0 *L, void *p);
void lua_rawset_008BCEE0(lua_State_008BCEE0 *L, int idx);
}

class cSCLua_008BCEE0;
typedef void (*LuaErrFn)(cSCLua_008BCEE0 *self, int status, const char *msg);

// host object of the Lua state (name inferred): AddRef/Release and a error callback
class cLuaHost_008BCEE0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cSCLua_008BCEE0 *CreateLua_008BCEE0(); virtual void H4_008BCEE0(); virtual void H5_008BCEE0(); virtual void H6_008BCEE0(); virtual void H7_008BCEE0();
	virtual void H8_008BCEE0(); virtual void H9_008BCEE0(); virtual void H10_008BCEE0(); virtual void H11_008BCEE0(); virtual void H12_008BCEE0();
	virtual void H13_008BCEE0();
	virtual LuaErrFn GetErrorHandler_008BCEE0();   // slot 14
};

class cSCLua_008BCEE0
{
public:
	virtual ~cSCLua_008BCEE0();
	virtual unsigned V01_008BCEE0();   // slot 1
	virtual unsigned V02();   // slot 2
	virtual cLuaHost_008BCEE0 * GetLua_008BCEE0();   // slot 3
	virtual void V04_008BCEE0();   // slot 4
	virtual void V05_008BCEE0();   // slot 5
	virtual void SetAux_008BCEE0(int v);   // slot 6
	virtual bool OnCreate_008BCEE0(cLuaHost_008BCEE0 *host, lua_State_008BCEE0 *state, int t);   // slot 7
	virtual bool OnDestroy();   // slot 8
	virtual void Pause_008BCEE0(int n);   // slot 9
	virtual int V10();   // slot 10
	virtual bool IsValid_008BCEE0();   // slot 11
	virtual bool V12_008BCEE0();   // slot 12
	virtual int V13_008BCEE0();   // slot 13
	virtual int GetTop_008BCEE0();   // slot 14
	virtual void SetTop(int idx);   // slot 15
	virtual void PushValue_008BCEE0(int idx);   // slot 16
	virtual void Remove(int idx);   // slot 17
	virtual void Insert(int idx);   // slot 18
	virtual void Pop_008BCEE0(int n);   // slot 19
	virtual void Replace(int idx);   // slot 20
	virtual void Move_008BCEE0(lua_State_008BCEE0 *to, int n);   // slot 21
	virtual bool GrowStack_008BCEE0(int n);   // slot 22
	virtual int Type(int idx);   // slot 23
	virtual const char * TypeName_008BCEE0(int tp);   // slot 24
	virtual bool IsNumber_008BCEE0(int idx);   // slot 25
	virtual bool IsString_008BCEE0(int idx);   // slot 26
	virtual bool IsCFunction_008BCEE0(int idx);   // slot 27
	virtual bool IsFunction_008BCEE0(int idx);   // slot 28
	virtual bool IsTable_008BCEE0(int idx);   // slot 29
	virtual bool IsUserData_008BCEE0(int idx);   // slot 30
	virtual bool IsLightUserData_008BCEE0(int idx);   // slot 31
	virtual bool IsBoolean_008BCEE0(int idx);   // slot 32
	virtual bool IsNil_008BCEE0(int idx);   // slot 33
	virtual bool IsNone_008BCEE0(int idx);   // slot 34
	virtual bool IsNoneOrNil_008BCEE0(int idx);   // slot 35
	virtual bool Equal_008BCEE0(int a, int b);   // slot 36
	virtual bool RawEqual_008BCEE0(int a, int b);   // slot 37
	virtual bool LessThan_008BCEE0(int a, int b);   // slot 38
	virtual int ToUint32_008BCEE0(int idx);   // slot 39
	virtual int ToSint32_008BCEE0(int idx);   // slot 40
	virtual double ToNumber_008BCEE0(int idx);   // slot 41
	virtual bool ToBoolean_008BCEE0(int idx);   // slot 42
	virtual const char * ToString_008BCEE0(int idx);   // slot 43
	virtual size_t Strlen(int idx);   // slot 44
	virtual lua_CFunction ToCFunction_008BCEE0(int idx);   // slot 45
	virtual void * ToUserData_008BCEE0(int idx);   // slot 46
	virtual lua_State_008BCEE0 * ToThread_008BCEE0(int idx);   // slot 47
	virtual void PushNil_008BCEE0();   // slot 48
	virtual void PushNumber_008BCEE0(double n);   // slot 49
	virtual void PushLString_008BCEE0(const char *s, size_t len);   // slot 50
	virtual void PushString_008BCEE0(const char *s);   // slot 51
	virtual void PushCClosure_008BCEE0(lua_CFunction fn, int n);   // slot 52
	virtual void PushBoolean_008BCEE0(bool b);   // slot 53
	virtual void PushLightUserData_008BCEE0(void *p);   // slot 54
	virtual void * NewUserData_008BCEE0(size_t sz);   // slot 55
	virtual void PushNewTable_008BCEE0();   // slot 56
	virtual void GetTable_008BCEE0(int idx);   // slot 57
	virtual void RawGet_008BCEE0(int idx);   // slot 58
	virtual void RawGetI_008BCEE0(int idx, int n);   // slot 59
	virtual void GetFunctionEnvironment_008BCEE0(int idx);   // slot 60
	virtual int GetMetaTable_008BCEE0(int idx);   // slot 61
	virtual void GetRegistryTable_008BCEE0();   // slot 62
	virtual void GetGlobalTable_008BCEE0();   // slot 63
	virtual void SetTable_008BCEE0(int idx);   // slot 64
	virtual void RawSet_008BCEE0(int idx);   // slot 65
	virtual void RawSetI_008BCEE0(int idx, int n);   // slot 66
	virtual void SetFunctionEnvironment_008BCEE0(int idx);   // slot 67
	virtual void SetMetaTable_008BCEE0(int idx);   // slot 68
	virtual void Call(int nargs, int nresults);   // slot 69
	virtual int CallProtected_008BCEE0(int nargs, int nresults, int errfunc, bool reset);   // slot 70
	virtual int DoFile_008BCEE0(const char *name);   // slot 71
	virtual int DoString_008BCEE0(const char *str);   // slot 72
	virtual int DoBuffer_008BCEE0(const char *buf, size_t sz, const char *name);   // slot 73
	virtual int Load(void *reader, void *data, const char *name);   // slot 74
	virtual int LoadFile_008BCEE0(const char *name);   // slot 75
	virtual int LoadString_008BCEE0(const char *str);   // slot 76
	virtual int LoadBuffer_008BCEE0(const char *buf, size_t sz, const char *name);   // slot 77
	virtual void Error(const char *msg);   // slot 78
	virtual int Next_008BCEE0(int idx);   // slot 79
	virtual void Concat_008BCEE0(int n);   // slot 80
	virtual void Register_008BCEE0(lua_CFunction fn, const char *name);   // slot 81
	virtual int GetUpValueIndex_008BCEE0(int n);   // slot 82
	virtual int Ref_008BCEE0();   // slot 83
	virtual void GetRef_008BCEE0(int ref);   // slot 84
	virtual void Unref_008BCEE0(int ref);   // slot 85
	virtual void SetGlobal_008BCEE0(const char *name);   // slot 86
	virtual void GetGlobal_008BCEE0(const char *name);   // slot 87
	virtual int V88_008BCEE0(int a);   // slot 88
	virtual void V89_008BCEE0(int a, const char *b);   // slot 89
	virtual void V90_008BCEE0(int a, const char *b);   // slot 90
	virtual int V91_008BCEE0();   // slot 91
	virtual int V92_008BCEE0(int a);   // slot 92
	virtual void V93_008BCEE0(int a, int b);   // slot 93
	virtual int V94_008BCEE0(int a);   // slot 94
	virtual void V95_008BCEE0(int a, int b);   // slot 95
	virtual void V96_008BCEE0(int a);   // slot 96
	virtual bool V97_008BCEE0(unsigned iid, void **ppv);   // slot 97
	virtual void V98_008BCEE0();   // slot 98
	virtual void V99_008BCEE0();   // slot 99
	virtual void V100_008BCEE0();   // slot 100
	virtual void V101_008BCEE0();   // slot 101
	virtual void V102_008BCEE0();   // slot 102
	int tag;
	lua_State_008BCEE0 *L;
	cRZAutoRefCount<cLuaHost_008BCEE0> obj;
	int aux;
};

struct sLuaThread_008BCEE0
{
	lua_State_008BCEE0 *state;
	lua_State_008BCEE0 *parent;
	std::vector<lua_State_008BCEE0 *> children;
	unsigned flags;
	int cls_008BCEE0;
	sLuaThread_008BCEE0() {}
	sLuaThread_008BCEE0(lua_State_008BCEE0 *s, lua_State_008BCEE0 *p, unsigned f) : state(s), parent(p), flags(f), cls_008BCEE0(0) {}
	bool operator==(const sLuaThread_008BCEE0 &o) const { return state == o.state; }
};

class cLuaThreads_008BCEE0   // (name inferred) the coroutine registry of the main Lua state
{
public:
	cLuaThreads_008BCEE0();
	~cLuaThreads_008BCEE0();
	int Status_008BCEE0(int id);
	bool IsValid(int id);
	bool Init(cLuaHost_008BCEE0 *h, lua_State_008BCEE0 *L);
	bool Shutdown();
	bool Kill(lua_State_008BCEE0 *killer, int id);
	int Resume_008BCEE0(lua_State_008BCEE0 *L, int id, int nargs);
	int GetParentId_008BCEE0(int id);
	int GetClass_008BCEE0(int id);
	lua_State_008BCEE0 *GetState_008BCEE0(int id);
	std::hash_map<int, sLuaThread_008BCEE0> map;
	cRZAutoRefCount<cLuaHost_008BCEE0> host;
	int nextId;
};

class cLuaMainBase_008BCEE0
{
public:
	virtual void M0_008BCEE0();
	int x;
};

class cLuaMain_008BCEE0 : public cLuaMainBase_008BCEE0, public cSCLua_008BCEE0   // (name inferred)
{
public:
	int pad;
	cLuaThreads_008BCEE0 mgr;   // +0x20
};

__forceinline cSCLua_008BCEE0 *&LuaHostOf_008BCEE0(lua_State_008BCEE0 *L) { return ((cSCLua_008BCEE0 **)L)[-1]; }

__forceinline cLuaThreads_008BCEE0 *LuaThreadsOf_008BCEE0(lua_State_008BCEE0 *L)
{
	lua_State_008BCEE0 *mt = L->l_G->mainthread;
	cSCLua_008BCEE0 **pp = (cSCLua_008BCEE0 **)mt - 1;
	cLuaMain_008BCEE0 *m = static_cast<cLuaMain_008BCEE0 *>(*pp);
	return &m->mgr;
}











#pragma code_seg(".text$008BCEE0")
bool cLuaThreads_008BCEE0::Kill(lua_State_008BCEE0 *killer, int id)
{
	std::hash_map<int, sLuaThread_008BCEE0>::iterator it = map.find(id);
	if (it != map.end())
	{
		sLuaThread_008BCEE0 &t = it->second;
		bool isChild = (t.flags >> 4) & 1;
		if (!isChild || killer == t.state || t.parent == killer || !killer)
		{
			while (!t.children.empty())
			{
				cSCLua_008BCEE0 *child = LuaHostOf_008BCEE0(t.children.back());
				if (child)
					Kill(t.state, child->V10());
			}
			cSCLua_008BCEE0 *host = LuaHostOf_008BCEE0(t.state);
			if (host && host->OnDestroy())
			{
				if (isChild)
				{
					cSCLua_008BCEE0 *parentHost = LuaHostOf_008BCEE0(t.parent);
					if (parentHost)
					{
						std::hash_map<int, sLuaThread_008BCEE0>::iterator pit = map.find(parentHost->V10());
						if (pit != map.end())
						{
														std::vector<lua_State_008BCEE0 *>::iterator last = pit->second.children.end();
							std::vector<lua_State_008BCEE0 *>::iterator f = std::find(pit->second.children.begin(), last, t.state);
							if (f != last)
							{
								pit->second.children[f - pit->second.children.begin()] = last[-1];
								pit->second.children.pop_back();
							}
						}
					}
				}
				lua_State_008BCEE0 *st = t.state;
				lua_pushlightuserdata_008BCEE0(st, st);
				lua_pushnil_008BCEE0(st);
				lua_rawset_008BCEE0(st, -10000);
				host->V02();
				LuaHostOf_008BCEE0(st) = 0;
				map.erase(id);
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()


#pragma code_seg()

#pragma code_seg()
// submitted: noratheexplora
