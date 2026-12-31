// Two groups of small forwarders (the file name is historical).
// 1. The forwarding methods of the game's Lua host object: it derives from the framework's Lua thread
// (cSCLua here, +8) and Lua (cLuaAux, +0x1C) classes and overrides their methods for its own
// interface cISCLua (+0x40) with plain calls of the base versions. Names inferred.
// 2. AddRef and Release of the Direct3D 7 driver and a forwarder of its vertex buffer manager.
// The adjustor thunks of these classes come from the compiler, in the sources of the constructors
// (SCLua.cpp and DX7DevState2.cpp).
#include <stddef.h>
#include "gzcom.h"
#include "cRZRefCount.h"
#include "cRZUnknown.h"
#include "cISCLua.h"
#include "cSCLua.h"



// +0x1C: the garbage collector interface (src/game/cLuaAux/SCLuaAux.cpp)
class cLuaAux
{
public:
	virtual int GetGCCount();
	virtual int GetGCThreshold();
	virtual void SetGCThreshold(int n);
	char pad_0x4[0x20];
};


class cSC4LuaHost : public cRZUnknown, public cSCLua, public cLuaAux, public cISCLua
{
public:
	virtual int GetTop();
	virtual void SetTop(int idx);
	virtual void PushValue(int idx);
	virtual void Remove(int idx);
	virtual void Insert(int idx);
	virtual void Pop(int n);
	virtual int Type(int idx);
	virtual const char *TypeName(int tp);
	virtual bool IsNumber(int idx);
	virtual bool IsBoolean(int idx);
	virtual bool IsString(int idx);
	virtual bool IsCFunction(int idx);
	virtual int Tag(int a);
	virtual bool Equal(int a, int b);
	virtual bool LessThan(int a, int b);
	virtual uint32_t ToUint32(int idx);
	virtual double ToNumber(int idx);
	virtual const char *ToString(int idx);
	virtual size_t Strlen(int idx);
	virtual lua_CFunction ToCFunction(int idx);
	virtual void *ToUserData(int idx);
	virtual int ToUserTag(int a);
	virtual bool ToBoolean(int idx);
	virtual void PushNil();
	virtual void PushLString(const char *s, size_t len);
	virtual void PushString(const char *s);
	virtual void PushCClosure(lua_CFunction fn, int n);
	virtual void PushUserTag(void *p, int tag);
	virtual void PushBoolean(bool b);
	virtual void GetGlobal(const char *name);
	virtual void GetTable(int idx);
	virtual void RawGet(int idx);
	virtual void RawGetI(int idx, int n);
	virtual void GetGlobals();
	virtual void GetTagMethod(int a, const char *b);
	virtual void GetRef(int ref);
	virtual void NewTable();
	virtual void SetGlobal(const char *name);
	virtual void SetTable(int idx);
	virtual void RawSet(int idx);
	virtual void RawSetI(int idx, int n);
	virtual void SetTagMethod(int a, const char *b);
	virtual void RawCall(int nargs, int nresults);
	virtual int DoFile(const char *name);
	virtual int DoString(const char *str);
	virtual int DoBuffer(const char *buf, size_t sz, const char *name);
	virtual int GetGCCount();
	virtual int GetGCThreshold();
	virtual void SetGCThreshold(int n);
	virtual int NewTag();
	virtual int CopyTagMethods(int a, int b);
	virtual void SetTag(int a);
	virtual void Unref(int ref);
	virtual int Next(int idx);
	virtual void Error(const char *msg);
	virtual void Concat(int n);
	virtual void *NewUserData(size_t sz);
	virtual void Register(lua_CFunction fn, const char *name);
	virtual void PushUserData(void *p, int tag);
	virtual int CloneTag(int a);
	virtual bool IsFunction(int idx);
	virtual bool IsTable(int idx);
	virtual bool IsUserData(int idx);
	virtual bool IsNil(int idx);
};

#pragma code_seg(".text$008801C0")
int cSC4LuaHost::GetTop()
{
	return cSCLua::GetTop();
}

#pragma code_seg(".text$008801D0")
void cSC4LuaHost::SetTop(int idx)
{
	cSCLua::SetTop(idx);
}

#pragma code_seg(".text$008801E0")
void cSC4LuaHost::PushValue(int idx)
{
	cSCLua::PushValue(idx);
}

#pragma code_seg(".text$008801F0")
void cSC4LuaHost::Remove(int idx)
{
	cSCLua::Remove(idx);
}

#pragma code_seg(".text$00880200")
void cSC4LuaHost::Insert(int idx)
{
	cSCLua::Insert(idx);
}

#pragma code_seg(".text$00880210")
void cSC4LuaHost::Pop(int n)
{
	cSCLua::Pop(n);
}

#pragma code_seg(".text$00880220")
int cSC4LuaHost::Type(int idx)
{
	return cSCLua::Type(idx);
}

#pragma code_seg(".text$00880230")
const char *cSC4LuaHost::TypeName(int tp)
{
	return cSCLua::TypeName(tp);
}

#pragma code_seg(".text$00880240")
bool cSC4LuaHost::IsNumber(int idx)
{
	return cSCLua::IsNumber(idx);
}

#pragma code_seg(".text$00880250")
bool cSC4LuaHost::IsBoolean(int idx)
{
	return cSCLua::IsBoolean(idx);
}

#pragma code_seg(".text$00880260")
bool cSC4LuaHost::IsString(int idx)
{
	return cSCLua::IsString(idx);
}

#pragma code_seg(".text$00880270")
bool cSC4LuaHost::IsCFunction(int idx)
{
	return cSCLua::IsCFunction(idx);
}

#pragma code_seg(".text$00880280")
int cSC4LuaHost::Tag(int a)
{
	return cSCLua::Tag(a);
}

#pragma code_seg(".text$00880290")
bool cSC4LuaHost::Equal(int a, int b)
{
	return cSCLua::Equal(a, b);
}

#pragma code_seg(".text$008802A0")
bool cSC4LuaHost::LessThan(int a, int b)
{
	return cSCLua::LessThan(a, b);
}

#pragma code_seg(".text$008802B0")
uint32_t cSC4LuaHost::ToUint32(int idx)
{
	return cSCLua::ToUint32(idx);
}

#pragma code_seg(".text$008802C0")
double cSC4LuaHost::ToNumber(int idx)
{
	return cSCLua::ToNumber(idx);
}

#pragma code_seg(".text$008802D0")
const char *cSC4LuaHost::ToString(int idx)
{
	return cSCLua::ToString(idx);
}

#pragma code_seg(".text$008802E0")
size_t cSC4LuaHost::Strlen(int idx)
{
	return cSCLua::Strlen(idx);
}

#pragma code_seg(".text$008802F0")
lua_CFunction cSC4LuaHost::ToCFunction(int idx)
{
	return cSCLua::ToCFunction(idx);
}

#pragma code_seg(".text$00880300")
void *cSC4LuaHost::ToUserData(int idx)
{
	return cSCLua::ToUserData(idx);
}

#pragma code_seg(".text$00880310")
int cSC4LuaHost::ToUserTag(int a)
{
	return cSCLua::ToUserTag(a);
}

#pragma code_seg(".text$00880320")
bool cSC4LuaHost::ToBoolean(int idx)
{
	return cSCLua::ToBoolean(idx);
}

#pragma code_seg(".text$00880330")
void cSC4LuaHost::PushNil()
{
	cSCLua::PushNil();
}

#pragma code_seg(".text$00880360")
void cSC4LuaHost::PushLString(const char *s, size_t len)
{
	cSCLua::PushLString(s, len);
}

#pragma code_seg(".text$00880370")
void cSC4LuaHost::PushString(const char *s)
{
	cSCLua::PushString(s);
}

#pragma code_seg(".text$00880380")
void cSC4LuaHost::PushCClosure(lua_CFunction fn, int n)
{
	cSCLua::PushCClosure(fn, n);
}

#pragma code_seg(".text$00880390")
void cSC4LuaHost::PushUserTag(void *p, int tag)
{
	cSCLua::PushUserTag(p, tag);
}

#pragma code_seg(".text$008803A0")
void cSC4LuaHost::PushBoolean(bool b)
{
	cSCLua::PushBoolean(b);
}

#pragma code_seg(".text$008803B0")
void cSC4LuaHost::GetGlobal(const char *name)
{
	cSCLua::GetGlobal(name);
}

#pragma code_seg(".text$008803C0")
void cSC4LuaHost::GetTable(int idx)
{
	cSCLua::GetTable(idx);
}

#pragma code_seg(".text$008803D0")
void cSC4LuaHost::RawGet(int idx)
{
	cSCLua::RawGet(idx);
}

#pragma code_seg(".text$008803E0")
void cSC4LuaHost::RawGetI(int idx, int n)
{
	cSCLua::RawGetI(idx, n);
}

#pragma code_seg(".text$008803F0")
void cSC4LuaHost::GetGlobals()
{
	cSCLua::GetGlobalTable();
}

#pragma code_seg(".text$00880400")
void cSC4LuaHost::GetTagMethod(int a, const char *b)
{
	cSCLua::GetTagMethod(a, b);
}

#pragma code_seg(".text$00880410")
void cSC4LuaHost::GetRef(int ref)
{
	cSCLua::GetRef(ref);
}

#pragma code_seg(".text$00880420")
void cSC4LuaHost::NewTable()
{
	cSCLua::PushNewTable();
}

#pragma code_seg(".text$00880430")
void cSC4LuaHost::SetGlobal(const char *name)
{
	cSCLua::SetGlobal(name);
}

#pragma code_seg(".text$00880440")
void cSC4LuaHost::SetTable(int idx)
{
	cSCLua::SetTable(idx);
}

#pragma code_seg(".text$00880450")
void cSC4LuaHost::RawSet(int idx)
{
	cSCLua::RawSet(idx);
}

#pragma code_seg(".text$00880460")
void cSC4LuaHost::RawSetI(int idx, int n)
{
	cSCLua::RawSetI(idx, n);
}

#pragma code_seg(".text$00880470")
void cSC4LuaHost::SetTagMethod(int a, const char *b)
{
	cSCLua::SetTagMethod(a, b);
}

#pragma code_seg(".text$008804B0")
void cSC4LuaHost::RawCall(int nargs, int nresults)
{
	cSCLua::Call(nargs, nresults);
}

#pragma code_seg(".text$008804C0")
int cSC4LuaHost::DoFile(const char *name)
{
	return cSCLua::DoFile(name);
}

#pragma code_seg(".text$008804D0")
int cSC4LuaHost::DoString(const char *str)
{
	return cSCLua::DoString(str);
}

#pragma code_seg(".text$008804E0")
int cSC4LuaHost::DoBuffer(const char *buf, size_t sz, const char *name)
{
	return cSCLua::DoBuffer(buf, sz, name);
}

#pragma code_seg(".text$008804F0")
int cSC4LuaHost::GetGCCount()
{
	return cLuaAux::GetGCCount();
}

#pragma code_seg(".text$00880500")
int cSC4LuaHost::GetGCThreshold()
{
	return cLuaAux::GetGCThreshold();
}

#pragma code_seg(".text$00880510")
void cSC4LuaHost::SetGCThreshold(int n)
{
	cLuaAux::SetGCThreshold(n);
}

#pragma code_seg(".text$00880520")
int cSC4LuaHost::NewTag()
{
	return cSCLua::NewTag();
}

#pragma code_seg(".text$00880530")
int cSC4LuaHost::CopyTagMethods(int a, int b)
{
	return cSCLua::CopyTagMethods(a, b);
}

#pragma code_seg(".text$00880540")
void cSC4LuaHost::SetTag(int a)
{
	cSCLua::SetTag(a);
}

#pragma code_seg(".text$00880550")
void cSC4LuaHost::Unref(int ref)
{
	cSCLua::Unref(ref);
}

#pragma code_seg(".text$00880560")
int cSC4LuaHost::Next(int idx)
{
	return cSCLua::Next(idx);
}

#pragma code_seg(".text$00880620")
void cSC4LuaHost::Error(const char *msg)
{
	cSCLua::Error(msg);
}

#pragma code_seg(".text$00880630")
void cSC4LuaHost::Concat(int n)
{
	cSCLua::Concat(n);
}

#pragma code_seg(".text$00880640")
void *cSC4LuaHost::NewUserData(size_t sz)
{
	return cSCLua::PushNewUserData(sz);
}

#pragma code_seg(".text$00880650")
void cSC4LuaHost::Register(lua_CFunction fn, const char *name)
{
	cSCLua::Register(fn, name);
}

#pragma code_seg(".text$00880660")
void cSC4LuaHost::PushUserData(void *p, int tag)
{
	cSCLua::PushUserTag(p, tag);
}

#pragma code_seg(".text$00880670")
int cSC4LuaHost::CloneTag(int a)
{
	return cSCLua::CloneTag(a);
}

#pragma code_seg(".text$00880680")
bool cSC4LuaHost::IsFunction(int idx)
{
	return cSCLua::IsFunction(idx);
}

#pragma code_seg(".text$00880690")
bool cSC4LuaHost::IsTable(int idx)
{
	return cSCLua::IsTable(idx);
}

#pragma code_seg(".text$008806A0")
bool cSC4LuaHost::IsUserData(int idx)
{
	return cSCLua::IsUserData(idx);
}

#pragma code_seg(".text$008806B0")
bool cSC4LuaHost::IsNil(int idx)
{
	return cSCLua::IsNil(idx);
}

namespace nSGLDX7
{
// the driver's interfaces (complete in GLDriver.h, which needs windows.h)
class cIGZGBufferRegionExtension : public cIGZUnknown {};
class cIGZGSnapshotExtension : public cIGZUnknown {};
class cIGZGLightingExtension : public cIGZUnknown {};
class cIGZGDriver : public cIGZUnknown {};

// the driver: the reference count is its last base, at +0x10
class cGDriver : public cIGZGBufferRegionExtension, public cIGZGSnapshotExtension,
	public cIGZGLightingExtension, public cIGZGDriver, public cRZRefCount
{
public:
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cPrimitiveManager
{
public:
	long QueueVersionA(uint32_t format, uint32_t prim, int srcStride, uint32_t first, uint32_t count, const void *data, uint32_t idxCount, uint16_t *idx);
	long Queue(uint32_t format, uint32_t prim, int srcStride, uint32_t first, uint32_t count, const void *data, uint32_t idxCount, uint16_t *idx);   // 0x00889E00
};

#pragma code_seg(".text$00881E60")
uint32_t cGDriver::AddRef()
{
	return cRZRefCount::AddRef();
}

#pragma code_seg(".text$00881E70")
uint32_t cGDriver::Release()
{
	return cRZRefCount::Release();
}

#pragma code_seg(".text$0088A230")
long cPrimitiveManager::QueueVersionA(uint32_t format, uint32_t prim, int srcStride, uint32_t first, uint32_t count, const void *data, uint32_t idxCount, uint16_t *idx)
{
	return Queue(format, prim, srcStride, first, count, data, idxCount, idx);
}
}   // namespace nSGLDX7
#pragma code_seg()
