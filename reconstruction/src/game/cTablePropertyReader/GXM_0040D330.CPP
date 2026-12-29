// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice_0040D330 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice_0040D330 interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice_0040D330, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable_0040D330 (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// ---- cSC4Advisor_0040D330 (Mac: cSC4Advisor_0040D330, 0x40D380-0x411000) and its derived_0040D330 class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor_0040D330 (0xA811B0), +0xC cIGZSerializable_0040D330
// (0xA81194), +0x10 cIGZMessageTarget_0040D330 (0xA81184), members from +0x14.
#include <map>
#include <list>


class cISCLua_0040D330 : public cIGZUnknown
{
public:
	virtual bool Open(int) = 0;
	virtual void Close() = 0;
	virtual void* AsIGZLua5() = 0;
	virtual int32_t GetTop() = 0;
	virtual void SetTop(int32_t) = 0;
	virtual void PushValue(int32_t) = 0;
	virtual void Remove(int32_t) = 0;
	virtual void Insert(int32_t) = 0;
	virtual void Pop(int32_t) = 0;
	virtual int Type(int32_t) = 0;
	virtual const char* TypeName(int) = 0;
	virtual bool IsNumber(int32_t) = 0;
	virtual bool IsString(int32_t) = 0;
	virtual bool IsCFunction(int32_t) = 0;
	virtual int32_t Tag(int32_t) = 0;
	virtual bool IsBoolean(int32_t) = 0;
	virtual bool Equal(int32_t, int32_t) = 0;
	virtual bool LessThan(int32_t, int32_t) = 0;
	virtual uint32_t ToUint32(int32_t) = 0;
	virtual int32_t ToSint32(int32_t) = 0;
	virtual double ToNumber(int32_t) = 0;
	virtual const char* ToString(int32_t) = 0;
	virtual uint32_t Strlen(int32_t) = 0;
	virtual void* ToCFunction(int32_t) = 0;
	virtual void* ToUserData(int32_t) = 0;
	virtual int32_t ToUserTag(int32_t) = 0;
	virtual bool ToBoolean(int32_t) = 0;
	virtual void PushNil() = 0;
	virtual void PushNumber(double) = 0;
	virtual void PushLString(char const*, uint32_t) = 0;
	virtual void PushString(char const*) = 0;
	virtual void PushCClosure(void* fn, int32_t nargs) = 0;
	virtual void PushUserTag(void*, int32_t) = 0;
	virtual void PushBoolean(bool) = 0;
	virtual void GetGlobal(char const*) = 0;
	virtual void GetTable(int32_t) = 0;
	virtual void RawGet(int32_t) = 0;
	virtual void RawGetI(int32_t, int32_t) = 0;
	virtual void GetGlobals() = 0;
	virtual void GetTagMethod(int32_t, char const*) = 0;
	virtual void GetRef(int32_t) = 0;
	virtual int32_t NewTable() = 0;
	virtual void SetGlobal(char const*) = 0;
	virtual void SetTable(int32_t) = 0;
	virtual void RawSet(int32_t) = 0;
	virtual void RawSetI(int32_t, int32_t) = 0;
	virtual void SetTagMethod(int32_t, char const*) = 0;
	virtual int32_t Ref(int32_t) = 0;
	virtual int32_t CallProtected(int32_t nargs, int32_t nresults) = 0;
	virtual void RawCall(int32_t nargs, int32_t nresults) = 0;
	virtual void DoFile(char const*) = 0;
	virtual void DoString(char const*) = 0;
	virtual void DoBuffer(char const*, int32_t, char const*) = 0;
	virtual int32_t GetGCCount() = 0;
	virtual int32_t GetGCThreshold() = 0;
	virtual void SetGCThreshold(int32_t) = 0;
	virtual int32_t NewTag() = 0;
	virtual int32_t CopyTagMethods(int32_t, int32_t) = 0;
	virtual void SetTag(int32_t) = 0;
	virtual void Unref(int32_t) = 0;
	virtual int32_t Next(int32_t) = 0;
	virtual int32_t GetN(int32_t) = 0;
	virtual void Error(char const*) = 0;
	virtual void Concat(int32_t) = 0;
	virtual void* NewUserData(uint32_t) = 0;
	virtual void Register(void*, char const*) = 0;
	virtual void PushUserData(void*, int32_t) = 0;
	virtual void CloneTag(int32_t) = 0;
	virtual bool IsFunction(int32_t) = 0;
	virtual bool IsTable(int32_t) = 0;
	virtual bool IsUserData(int32_t) = 0;
	virtual bool IsNil(int32_t) = 0;
	virtual uint32_t ToDataRegistryEntryID(void*, int32_t) = 0;
	virtual void* ToDataRegistryNode(void*, int32_t) = 0;
	virtual void* ToDataRegistryValue(void*, int32_t) = 0;
};

// Table reader (Mac-less; names inferred): +0 lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString_0040D330 holding the last string read.
struct sLuaStr_0040D330
{
	const void *vptr;
	std::string str;
	uint32_t refCount;
};

class cLuaTableReader_0040D330
{
public:
	cLuaTableReader_0040D330(cISCLua_0040D330 *lua, const char *globalName, int index);   // 0x004084E0
	__forceinline ~cLuaTableReader_0040D330() {}
	int GetInt(int index);                    // 0x0040D330
	int mTop;
	int mTable;
	cISCLua_0040D330 *mLua;
	bool mValid;
	sLuaStr_0040D330 mString;
};


#pragma code_seg(".text$0040D330")
int cLuaTableReader_0040D330::GetInt(int index)
{
	if (mValid)
	{
		mLua->PushNumber((double)index);
		mLua->GetTable(-2);
		int value = mLua->ToSint32(-1);
		mLua->Pop(1);
		return value;
	}
	return 0;
}





#pragma code_seg()
