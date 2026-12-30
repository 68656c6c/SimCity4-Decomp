// cSCLua_00880F50::GDRExchangeExtention (Mac name): Lua C function that reads or writes one exported property of a game object. Upvalue 1 is
// the registry that knows the object, 2 the property key, 3 the owning Lua host. With an
// argument on the stack the value is converted to a variant and stored; without one the
// property is read and pushed. Always reports one result. (Interface names are inferred.)
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "cIGZLua5Thread.h"
#include "cRZUnknown.h"

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	virtual ~cRZString() {}

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

class cRZVariant   // TODO(layout): the cIGZVariant interface is not declared; only the calls used here
{
public:
	cRZVariant();                              // 0x009166D4
	~cRZVariant();                             // 0x00915EB5
	uint32_t GetType() const { return type; }
	void SetValBool(bool value);               // 0x00916657
	void SetValFloat64(double value);          // 0x009166AA
	void SetValString(const cIGZString &src);  // 0x009166CF
	void SetValUnknown(cIGZUnknown *src);      // 0x0091663F
	bool GetValBool() const;                   // 0x0091559F
	double GetValFloat64() const;              // 0x00915694
	cIGZUnknown *GetValUnknown();              // 0x009157A3
	bool GetValString(cIGZString &out) const;  // 0x00917ADB
private:
	void *vtable;
	uint32_t value[2];
	uint16_t count;
	uint16_t type;
	uint32_t refCount;
};

extern const char *kLuaEntryKey_00880F50;   // 0x00B12270

enum { kLuaRegistryIndex = -10000 };

class cISC4GameDataRegistry_00880F50   // TODO(layout)
{
public:
	virtual void vfn_0x0_00880F50(); virtual void vfn_0x4_00880F50(); virtual void vfn_0x8_00880F50(); virtual void vfn_0xc_00880F50();
	virtual void vfn_0x10_00880F50(); virtual void vfn_0x14_00880F50(); virtual void vfn_0x18_00880F50(); virtual void vfn_0x1c_00880F50();
	virtual void vfn_0x20_00880F50();
	virtual void *GetEntryID(cIGZUnknown *object);   // +0x24
	virtual cIGZUnknown *GetNode(void *key);   // +0x28
	virtual void vfn_0x2c_00880F50();
	virtual bool IsValidEntry(void *key);   // +0x30
	virtual bool IsNodeEntry(void *key);   // +0x34
	virtual void vfn_0x38_00880F50();
	virtual void DoValueExchange(void *key, cRZVariant *value, bool store);   // +0x3c
};
// the bases at +0x00 and +0x08: vtables 0x00AC4444 and 0x00AC42C0
class cSCLua : public cRZUnknown, public cIGZLua5Thread   // TODO(layout)
{
};

#pragma code_seg(".text$00880F50")
int __cdecl LuaExchangeProperty_00880F50(lua_State *L)
{
	cIGZLua5Thread *thread = reinterpret_cast<cIGZLua5Thread **>(L)[-1];
	cISC4GameDataRegistry_00880F50 *registry = static_cast<cISC4GameDataRegistry_00880F50 *>(thread->ToUserData(thread->GetUpValueIndex(1)));
	void *key = thread->ToUserData(thread->GetUpValueIndex(2));
	cSCLua *host = static_cast<cSCLua *>(thread->ToUserData(thread->GetUpValueIndex(3)));
	if (registry->IsValidEntry(key))
	{
		bool store = thread->GetTop() > 0;
		cRZVariant value;
		if (store)
		{
			switch (thread->Type(1))
			{
			case cIGZLua5Thread::LuaTypeString:
				value.SetValString(cRZString(thread->ToString(1)));
				break;
			case cIGZLua5Thread::LuaTypeBoolean:
				value.SetValBool(thread->ToBoolean(1));
				break;
			case cIGZLua5Thread::LuaTypeNumber:
				value.SetValFloat64(thread->ToNumber(1));
				break;
			case cIGZLua5Thread::LuaTypeTable:
			{
				cIGZUnknown *object = 0;
				thread->PushString(kLuaEntryKey_00880F50);
				thread->RawGet(1);
				void *objectKey = thread->ToUserData(-1);
				if (objectKey && registry->IsValidEntry(objectKey) && registry->IsNodeEntry(objectKey))
					object = registry->GetNode(objectKey);
				value.SetValUnknown(object);
				thread->Pop(1);
				break;
			}
			case cIGZLua5Thread::LuaTypeNil:
				value.SetValUnknown(0);
				break;
			default:
				value.SetValFloat64(0.0);
				break;
			}
		}
		registry->DoValueExchange(key, &value, store);
		if (!store)
		{
			uint32_t type = value.GetType();
			cRZString text;
			switch (type)
			{
			case 1:
				thread->PushBoolean(value.GetValBool());
				break;
			case 2: case 3: case 4: case 5: case 6: case 7: case 8:
			case 9: case 10: case 11: case 12: case 13: case 14:
				thread->PushNumber(value.GetValFloat64());
				break;
			case 16:
			{
				void *objectKey = registry->GetEntryID(value.GetValUnknown());
				if (objectKey)
				{
					host->PushLightUserData(objectKey);
					host->RawGet(kLuaRegistryIndex);
					host->Move(L, 1);
				}
				else
					thread->PushNil();
				break;
			}
			default:
				value.GetValString(text);
				thread->PushString(text.ToChar());
				break;
			}
		}
	}
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
