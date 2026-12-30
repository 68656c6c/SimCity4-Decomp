#ifndef SC4_CIGZLUA5THREAD_H
#define SC4_CIGZLUA5THREAD_H
// cIGZLua5Thread (IID 0xEB2810F1, asked for at 0x008B8D06): one Lua 5.0 thread and its stack, 97 slots. Most methods call the function of
// the Lua API with the same purpose; an index counts from the bottom of the stack, a negative one from its top. Not cISCLua, the game's own
// Lua interface: it repeats many of these names in other slots.
// Names and arguments: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll) and the Mac build (work/gx/classtables, names/mac64_pairs.tsv).
// Order and bytes of arguments: the vtables 0x00AC8FC0 (cGZLua5Thread), 0x00AC8DD0 (cGZLua5) and 0x00AC42C0 (cSCLua), each at +8 of its class.
// Where gzcom-dll and the methods of 0x00AC8FC0 disagree, the header follows the program:
//   a value where gzcom-dll has void: 55 (0x008B7AF0), 71 to 74 (0x008B7F90, 0x008B7FE0, 0x008B8030, 0x008B8090), 79 (0x008B8130), 94 (0x008B8750)
//   no value where gzcom-dll has int32_t: 9 (0x008B6C30), 67 (0x008B7EA0), 68 (0x008B7EF0)
//   the result of lua_tothread itself, not a cIGZLua5Thread *: 47 (0x008B7880)
//   the function itself, handed on to lua_pushcclosure, not a pointer to it: the first argument of 52 (0x008B7A00)
#include <stddef.h>
#include "gzcom.h"

class cIGZLua5;
struct lua_State;
typedef int (*lua_CFunction)(lua_State *L);
typedef const char *(*lua_Chunkreader)(lua_State *L, void *data, size_t *size);

class cIGZLua5Thread : public cIGZUnknown
{
public:
	// The numbers of Lua 5.0: the table of type names at 0x00ACB8D8, and the comparisons in slots 28, 29 and 31 to 35.
	enum LuaType
	{
		LuaTypeNone = -1,
		LuaTypeNil = 0,
		LuaTypeBoolean = 1,
		LuaTypeLightUserData = 2,
		LuaTypeNumber = 3,
		LuaTypeString = 4,
		LuaTypeTable = 5,
		LuaTypeFunction = 6,
		LuaTypeUserData = 7,
		LuaTypeThread = 8
	};

	virtual cIGZLua5 *GetLua() = 0;   // slot 3
	virtual lua_State *GetContext() = 0;
	virtual void *GetUserContext() const = 0;   // slot 5
	virtual void SetUserContext(void *context) = 0;
	virtual bool OnCreate(cIGZLua5 *lua, lua_State *context, int32_t id) = 0;
	virtual bool OnDestroy() = 0;

	virtual void Pause(int32_t resultCount) = 0;
	virtual int32_t GetID() = 0;   // slot 10
	virtual bool IsValid() = 0;
	virtual bool Destroy() = 0;
	virtual int32_t Status() = 0;

	virtual int32_t GetTop() = 0;
	virtual void SetTop(int32_t index) = 0;   // slot 15

	virtual void PushValue(int32_t index) = 0;
	virtual void Remove(int32_t index) = 0;
	virtual void Insert(int32_t index) = 0;
	virtual void Pop(int32_t count) = 0;
	virtual void Replace(int32_t index) = 0;   // slot 20
	virtual void Move(lua_State *to, int32_t count) = 0;
	virtual bool GrowStack(int32_t count) = 0;

	virtual LuaType Type(int32_t index) = 0;
	virtual const char *TypeName(int32_t type) = 0;

	virtual bool IsNumber(int32_t index) = 0;   // slot 25
	virtual bool IsString(int32_t index) = 0;
	virtual bool IsCFunction(int32_t index) = 0;
	virtual bool IsFunction(int32_t index) = 0;
	virtual bool IsTable(int32_t index) = 0;
	virtual bool IsUserData(int32_t index) = 0;   // slot 30
	virtual bool IsLightUserData(int32_t index) = 0;
	virtual bool IsBoolean(int32_t index) = 0;
	virtual bool IsNil(int32_t index) = 0;
	virtual bool IsNone(int32_t index) = 0;
	virtual bool IsNoneOrNil(int32_t index) = 0;   // slot 35

	virtual bool Equal(int32_t index1, int32_t index2) = 0;
	virtual bool RawEqual(int32_t index1, int32_t index2) = 0;
	virtual bool LessThan(int32_t index1, int32_t index2) = 0;

	virtual uint32_t ToUint32(int32_t index) = 0;
	virtual int32_t ToSint32(int32_t index) = 0;   // slot 40
	virtual double ToNumber(int32_t index) = 0;
	virtual bool ToBoolean(int32_t index) = 0;
	virtual const char *ToString(int32_t index) = 0;
	virtual size_t Strlen(int32_t index) = 0;
	virtual lua_CFunction ToCFunction(int32_t index) = 0;   // slot 45
	virtual void *ToUserData(int32_t index) = 0;
	virtual lua_State *ToThread(int32_t index) = 0;

	virtual void PushNil() = 0;
	virtual void PushNumber(double value) = 0;
	virtual void PushLString(const char *text, int32_t length) = 0;   // slot 50
	virtual void PushString(const char *text) = 0;
	virtual void PushCClosure(lua_CFunction function, int32_t upValueCount) = 0;
	virtual void PushBoolean(bool value) = 0;
	virtual void PushLightUserData(void *data) = 0;
	virtual void *PushNewUserData(int32_t size) = 0;   // slot 55
	virtual void PushNewTable() = 0;

	virtual void GetTable(int32_t index) = 0;
	virtual void RawGet(int32_t index) = 0;
	virtual void RawGetI(int32_t index, int32_t key) = 0;
	virtual void GetFunctionEnvironment(int32_t index) = 0;   // slot 60
	virtual int32_t GetMetaTable(int32_t index) = 0;
	virtual void GetRegistryTable() = 0;
	virtual void GetGlobalTable() = 0;

	virtual void SetTable(int32_t index) = 0;
	virtual void RawSet(int32_t index) = 0;   // slot 65
	virtual void RawSetI(int32_t index, int32_t key) = 0;
	virtual void SetFunctionEnvironment(int32_t index) = 0;
	virtual void SetMetaTable(int32_t index) = 0;

	virtual void Call(int32_t argumentCount, int32_t resultCount) = 0;
	virtual int32_t CallProtected(int32_t argumentCount, int32_t resultCount, int32_t errorFunctionIndex, bool popErrorString) = 0;   // slot 70

	virtual int32_t DoFile(const char *fileName) = 0;
	virtual int32_t DoString(const char *text) = 0;
	virtual int32_t DoBuffer(const char *buffer, int32_t size, const char *name) = 0;
	virtual int32_t Load(lua_Chunkreader reader, void *data, const char *name) = 0;
	virtual int32_t LoadFile(const char *fileName) = 0;   // slot 75
	virtual int32_t LoadStringA(const char *text) = 0;   // slot 76: LoadString, as a macro of windows.h spells it; the Mac build has this name too
	virtual int32_t LoadBuffer(const char *buffer, int32_t size, const char *name) = 0;

	virtual void Error(const char *message) = 0;
	virtual int32_t Next(int32_t index) = 0;
	virtual void Concat(int32_t count) = 0;   // slot 80

	virtual void Register(lua_CFunction function, const char *name) = 0;
	virtual int32_t GetUpValueIndex(int32_t index) = 0;

	virtual int32_t Ref() = 0;
	virtual void GetRef(int32_t reference) = 0;
	virtual void Unref(int32_t reference) = 0;   // slot 85

	virtual void SetGlobal(const char *name) = 0;
	virtual void GetGlobal(const char *name) = 0;

	virtual int32_t Tag(int32_t index) = 0;
	virtual void GetTagMethod(int32_t tag, const char *event) = 0;
	virtual void SetTagMethod(int32_t tag, const char *event) = 0;   // slot 90
	virtual int32_t NewTag() = 0;
	virtual void SetTag(int32_t tag) = 0;
	virtual int32_t CopyTagMethods(int32_t to, int32_t from) = 0;
	virtual int32_t CloneTag(int32_t tag) = 0;
	virtual void PushUserTag(void *data, int32_t tag) = 0;   // slot 95
	virtual void *ToUserTag(int32_t index) = 0;   // slot 96
};

#endif
