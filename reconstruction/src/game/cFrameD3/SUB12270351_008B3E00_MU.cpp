#include <string.h>
#include <string>
#include <list>
typedef unsigned int uint32_t;

// codegen-only: novtable, because the string constructors of the binary (0x578390, 0x408BE0 and the copies
// expanded here) store no vtable of these interfaces before the call that allocates the text (plain interfaces: rel 0.444).
class __declspec(novtable) cIGZUnknown { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release(); };

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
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
};

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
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

struct lua_State_008B3E00;
struct lua_Debug_008B3E00 { char pad_0x00[0x60]; };
extern "C"
{
int lua_getstack_008B3E00(lua_State_008B3E00 *L, int level, lua_Debug_008B3E00 *ar);                     // 0x8B97E0
const char *lua_getlocal_008B3E00(lua_State_008B3E00 *L, const lua_Debug_008B3E00 *ar, int n);           // 0x8B9860
int lua_getinfo_008B3E00(lua_State_008B3E00 *L, const char *what, lua_Debug_008B3E00 *ar);               // 0x8BA340
const char *lua_getupvalue_008B3E00(lua_State_008B3E00 *L, int funcindex, int n);               // 0x8BB720
int lua_type_008B3E00(lua_State_008B3E00 *L, int index);                                        // 0x8BA890
void lua_settop_008B3E00(lua_State_008B3E00 *L, int index);                                     // 0x8BA6E0
}

struct cRZVariant
{
	cRZVariant();                          // 0x9166D4
	cRZVariant(const cRZVariant &other);   // 0x916712
	virtual ~cRZVariant();                 // 0x915EB5
	char pad_0x04[0x10];
};

// One line of the debugger's variable list (0x30 bytes); the copy constructor is 0x8B1970.
struct cScriptVariable_008B3E00
{
	int kind;           // +0x00: 1 local, 4 upvalue
	int type;           // +0x04: the script language's type code
	cRZString name;     // +0x08
	cRZVariant value;   // +0x1c
	cScriptVariable_008B3E00() : kind(0), type(-1) {}
};

struct cIGZLuaThread_008B3E00
{
	virtual void vfn_0x00_008B3E00() = 0;
	virtual void vfn_0x04_008B3E00() = 0;
	virtual void vfn_0x08_008B3E00() = 0;
	virtual void vfn_0x0c_008B3E00() = 0;
	virtual lua_State_008B3E00 *GetState() = 0;   // +0x10
};

class cGZWinLuaScriptView_008B3E00
{
public:
	bool ReadStackValue_008B3E00(cIGZLuaThread_008B3E00 *thread, cRZVariant &value);   // 0x8B0690
	int GetVariables(cIGZLuaThread_008B3E00 *thread, int level, uint32_t kinds, std::list<cScriptVariable_008B3E00> &variables, bool withValues);
};

#pragma code_seg(".text$008B3E00")
int cGZWinLuaScriptView_008B3E00::GetVariables(cIGZLuaThread_008B3E00 *thread, int level, uint32_t kinds, std::list<cScriptVariable_008B3E00> &variables, bool withValues)
{
	lua_State_008B3E00 *L = thread->GetState();
	variables.clear();
	if (kinds & 1)
	{
		lua_Debug_008B3E00 record;
		if (lua_getstack_008B3E00(L, level, &record))
		{
			int index = 1;
			for (const char *name = lua_getlocal_008B3E00(L, &record, index); name; name = lua_getlocal_008B3E00(L, &record, index))
			{
				cScriptVariable_008B3E00 variable;
				variable.kind = 1;
				variable.type = lua_type_008B3E00(L, 1);
				variable.name = cRZString(name);
				if (withValues)
					ReadStackValue_008B3E00(thread, variable.value);
				variables.push_back(variable);
				lua_settop_008B3E00(L, -2);
				++index;
			}
		}
	}
	if (kinds & 4)
	{
		lua_Debug_008B3E00 record;
		if (lua_getstack_008B3E00(L, level, &record))
		{
			int index = 1;
			lua_getinfo_008B3E00(L, "f", &record);
			for (const char *name = lua_getupvalue_008B3E00(L, -1, index); name; name = lua_getupvalue_008B3E00(L, -1, index))
			{
				cScriptVariable_008B3E00 variable;
				variable.kind = 4;
				variable.type = lua_type_008B3E00(L, 1);
				variable.name = cRZString(name);
				if (withValues)
					ReadStackValue_008B3E00(thread, variable.value);
				variables.push_back(variable);
				lua_settop_008B3E00(L, -2);
				++index;
			}
			lua_settop_008B3E00(L, -2);
		}
	}
	return 0;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
