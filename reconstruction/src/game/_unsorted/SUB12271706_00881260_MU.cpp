// Lua C function that calls a method exported by a game object. Upvalue 1 is the registry
// that knows the object, 2 the method key, 3 the owning Lua host with its argument and
// result lists. The Lua arguments become variants, the method is called and every result
// is pushed back, except the status parameter. Returns the number of results.
// (Interface names are inferred.)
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
	void SetValBool(bool value);               // 0x00916657
	void SetValFloat64(double value);          // 0x009166AA
	void SetValString(const cIGZString &src);  // 0x009166CF
	void SetValUnknown(cIGZUnknown *src);      // 0x0091663F
private:
	void *vtable;
	uint32_t value[2];
	uint16_t count;
	uint16_t type;
	uint32_t refCount;
};

extern const char *kLuaEntryKey_00881260;   // 0x00B12270

enum { kLuaRegistryIndex = -10000 };

class cIGZVariant   // TODO(layout)
{
public:
	virtual void vfn_0x0_00881260(); virtual void vfn_0x4_00881260(); virtual void vfn_0x8_00881260();
	virtual int GetType();   // +0xc
	virtual void vfn_0x10_00881260(); virtual void vfn_0x14_00881260(); virtual void vfn_0x18_00881260(); virtual void vfn_0x1c_00881260();
	virtual void vfn_0x20_00881260();
	virtual bool GetValBool();   // +0x24
	virtual void vfn_0x28_00881260(); virtual void vfn_0x2c_00881260(); virtual void vfn_0x30_00881260(); virtual void vfn_0x34_00881260();
	virtual void vfn_0x38_00881260(); virtual void vfn_0x3c_00881260(); virtual void vfn_0x40_00881260(); virtual void vfn_0x44_00881260();
	virtual void vfn_0x48_00881260(); virtual void vfn_0x4c_00881260(); virtual void vfn_0x50_00881260(); virtual void vfn_0x54_00881260();
	virtual void vfn_0x58_00881260(); virtual void vfn_0x5c_00881260(); virtual void vfn_0x60_00881260(); virtual void vfn_0x64_00881260();
	virtual void vfn_0x68_00881260(); virtual void vfn_0x6c_00881260(); virtual void vfn_0x70_00881260(); virtual void vfn_0x74_00881260();
	virtual void vfn_0x78_00881260(); virtual void vfn_0x7c_00881260(); virtual void vfn_0x80_00881260(); virtual void vfn_0x84_00881260();
	virtual void vfn_0x88_00881260(); virtual void vfn_0x8c_00881260(); virtual void vfn_0x90_00881260(); virtual void vfn_0x94_00881260();
	virtual void vfn_0x98_00881260();
	virtual double GetValFloat64();   // +0x9c
	virtual void vfn_0xa0_00881260(); virtual void vfn_0xa4_00881260(); virtual void vfn_0xa8_00881260(); virtual void vfn_0xac_00881260();
	virtual void vfn_0xb0_00881260(); virtual void vfn_0xb4_00881260(); virtual void vfn_0xb8_00881260(); virtual void vfn_0xbc_00881260();
	virtual void vfn_0xc0_00881260(); virtual void vfn_0xc4_00881260(); virtual void vfn_0xc8_00881260(); virtual void vfn_0xcc_00881260();
	virtual void vfn_0xd0_00881260(); virtual void vfn_0xd4_00881260(); virtual void vfn_0xd8_00881260();
	virtual void GetValString(cIGZString &out);   // +0xdc
	virtual void vfn_0xe0_00881260(); virtual void vfn_0xe4_00881260(); virtual void vfn_0xe8_00881260();
	virtual cIGZUnknown *GetValUnknown();   // +0xec
};
class cIGZCommandParameterSet_00881260   // TODO(layout)
{
public:
	virtual void vfn_0x0_00881260(); virtual void vfn_0x4_00881260(); virtual void vfn_0x8_00881260(); virtual void vfn_0xc_00881260();
	virtual void SetParameterCount(uint32_t count);   // +0x10
	virtual void vfn_0x14_00881260();
	virtual cIGZVariant *GetParameter(uint32_t id);   // +0x18
	virtual void SetParameter(uint32_t id, cRZVariant *value);   // +0x1c
	virtual void vfn_0x20_00881260(); virtual void vfn_0x24_00881260(); virtual void vfn_0x28_00881260(); virtual void vfn_0x2c_00881260();
	virtual void vfn_0x30_00881260();
	virtual uint32_t GetFirstParameterID();   // +0x34
	virtual uint32_t GetNextParameterID(uint32_t id);   // +0x38
};
class cISC4GameDataRegistry_00881260   // TODO(layout)
{
public:
	virtual void vfn_0x0_00881260(); virtual void vfn_0x4_00881260(); virtual void vfn_0x8_00881260(); virtual void vfn_0xc_00881260();
	virtual void vfn_0x10_00881260(); virtual void vfn_0x14_00881260(); virtual void vfn_0x18_00881260(); virtual void vfn_0x1c_00881260();
	virtual void vfn_0x20_00881260();
	virtual void *GetEntryID(cIGZUnknown *object);   // +0x24
	virtual cIGZUnknown *GetNode(void *key);   // +0x28
	virtual void vfn_0x2c_00881260();
	virtual bool IsValidEntry(void *key);   // +0x30
	virtual bool IsNodeEntry(void *key);   // +0x34
	virtual void vfn_0x38_00881260(); virtual void vfn_0x3c_00881260();
	virtual void DoValueCall(void *method, cIGZCommandParameterSet_00881260 *arguments, cIGZCommandParameterSet_00881260 *results);   // +0x40
};
const uint32_t kStatusParameterID = 0x2B999D2B;   // the key of cGZCommandParameterSet::SetStatusParameterValue

// the bases at +0x00 and +0x08: vtables 0x00AC4444 and 0x00AC42C0
class cSCLua : public cRZUnknown, public cIGZLua5Thread   // TODO(layout)
{
public:
	char pad_0xc[0x4c - 0xc];
	cIGZCommandParameterSet_00881260 *arguments;    // +0x4c
	cIGZCommandParameterSet_00881260 *results;      // +0x50
};

#pragma code_seg(".text$00881260")
int __cdecl LuaCallScriptMethod_00881260(lua_State *L)
{
	cIGZLua5Thread *thread = reinterpret_cast<cIGZLua5Thread **>(L)[-1];
	cISC4GameDataRegistry_00881260 *registry = static_cast<cISC4GameDataRegistry_00881260 *>(thread->ToUserData(thread->GetUpValueIndex(1)));
	void *method = thread->ToUserData(thread->GetUpValueIndex(2));
	cSCLua *host = static_cast<cSCLua *>(thread->ToUserData(thread->GetUpValueIndex(3)));
	if (registry->IsValidEntry(method))
	{
		host->arguments->SetParameterCount(0);
		host->results->SetParameterCount(0);
		int argumentCount = thread->GetTop();
		for (int i = 1; i <= argumentCount; i++)
		{
			cRZVariant value;
			switch (thread->Type(i))
			{
			case cIGZLua5Thread::LuaTypeString:
				value.SetValString(cRZString(thread->ToString(i)));
				break;
			case cIGZLua5Thread::LuaTypeBoolean:
				value.SetValBool(thread->ToBoolean(i));
				break;
			case cIGZLua5Thread::LuaTypeNumber:
				value.SetValFloat64(thread->ToNumber(i));
				break;
			case cIGZLua5Thread::LuaTypeTable:
			{
				cIGZUnknown *object = 0;
				thread->PushString(kLuaEntryKey_00881260);
				thread->RawGet(i);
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
			host->arguments->SetParameter(i - 1, &value);
		}

		registry->DoValueCall(method, host->arguments, host->results);
		cRZString text;
		int count = 0;
		for (uint32_t id = host->results->GetFirstParameterID(); id != 0xFFFFFFFF; id = host->results->GetNextParameterID(id))
		{
			if (id == kStatusParameterID)
				continue;
			cIGZVariant *result = host->results->GetParameter(id);
			if (result)
			{
				switch (result->GetType())
				{
				case 1:
					thread->PushBoolean(result->GetValBool());
					count++;
					break;
				case 2: case 3: case 4: case 5: case 6: case 7: case 8:
				case 9: case 10: case 11: case 12: case 13: case 14:
					thread->PushNumber(result->GetValFloat64());
					count++;
					break;
				case 16:
				{
					void *objectKey = registry->GetEntryID(result->GetValUnknown());
					if (objectKey)
					{
						host->PushLightUserData(objectKey);
						host->RawGet(kLuaRegistryIndex);
						host->Move(L, 1);
					}
					else
						thread->PushNil();
					count++;
					break;
				}
				default:
					result->GetValString(text);
					thread->PushString(text.ToChar());
					count++;
					break;
				}
			}
			else
			{
				thread->PushNil();
				count++;
			}
		}

		return count;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
