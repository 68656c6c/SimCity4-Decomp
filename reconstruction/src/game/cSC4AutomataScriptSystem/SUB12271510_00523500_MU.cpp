#include <list>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructors store only
// the cRZString vtable (no interface vtable store before it).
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


// codegen-only: as cRZString.h, the inline copy constructor is expanded in this function.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // out-of-line copy at 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	virtual ~cRZString() {}

	void MakeLower();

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
#include "cRZAutoRefCount.h"

class cIGZLuaState_00523500
{
public:
	virtual void vfn_0x00_00523500(); virtual unsigned int AddRef(); virtual unsigned int Release();
	virtual void vfn_0x0c_00523500(); virtual void vfn_0x10_00523500(); virtual void vfn_0x14_00523500(); virtual void vfn_0x18_00523500(); virtual void vfn_0x1c_00523500();
	virtual void vfn_0x20_00523500(); virtual void vfn_0x24_00523500(); virtual void vfn_0x28_00523500();
	virtual void Pop(int count);                         // +0x2c
	virtual void vfn_0x30_00523500(); virtual void vfn_0x34_00523500(); virtual void vfn_0x38_00523500(); virtual void vfn_0x3c_00523500(); virtual void vfn_0x40_00523500();
	virtual void vfn_0x44_00523500(); virtual void vfn_0x48_00523500(); virtual void vfn_0x4c_00523500(); virtual void vfn_0x50_00523500(); virtual void vfn_0x54_00523500();
	virtual void vfn_0x58_00523500(); virtual void vfn_0x5c_00523500();
	virtual const char *ToString(int index);             // +0x60
};
// Walks the fields of a table on the script stack.
class SCLuaTableRef_00523500
{
public:
	SCLuaTableRef_00523500(cIGZLuaState_00523500 *lua, const char *name);  // 0x5FCA70
	SCLuaTableRef_00523500(cIGZLuaState_00523500 *lua, int index);         // 0x5FB9C0
	bool Begin();                                        // 0x5FB730
	bool Next();                                         // 0x5FB770

	cIGZLuaState_00523500 *lua;
	cRZString key;
	int index;
	bool done;
};
bool __cdecl PushTableField_00523500(cIGZLuaState_00523500 *lua, const char *name, int tableIndex);                    // 0x5FB6A0
bool __cdecl GetTableNumber_00523500(cIGZLuaState_00523500 *lua, const char *name, float &value, int tableIndex);      // 0x5FB4E0
bool __cdecl GetTableNumber_00523500(cIGZLuaState_00523500 *lua, const char *name, int &value, int tableIndex);        // 0x5FB550
bool __cdecl ReadTableAsArray_00523500(cIGZLuaState_00523500 *lua, std::vector<float> &values, int tableIndex);        // 0x5FC100
bool __cdecl ReadTableAsArray_00523500(cIGZLuaState_00523500 *lua, std::vector<unsigned int> &values, int tableIndex); // 0x5FBE40
bool __cdecl ReadTableAsArray_00523500(cIGZLuaState_00523500 *lua, std::list<cRZString> &values, int tableIndex);      // 0x5FCB70
void __cdecl RZSprintf_00523500(cRZString &text, const char *format, ...);                                  // 0x90F574

// the game's vector takes the fill value of resize by reference (0x4623F0); the shared STLport header takes it by value
template <class T> class cGameVector_00523500 : public std::vector<T>
{
public:
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count) { resize(count, T()); }
};
struct tCurvePoint_00523500
{
	tCurvePoint_00523500() {}
	// the binary passes an unset point to 0x638E80 without copying it first: the default constructor sets nothing
	tCurvePoint_00523500(const tCurvePoint_00523500 &other) : x(other.x), y(other.y) {}
	float x, y;
};
class cSC4ResponseCurve_00523500
{
public:
	unsigned int SetResponseCurveData(const std::vector<tCurvePoint_00523500> &points);   // 0x5F4480
};
struct tControllerTemplate_00523500
{
	char pad_0x00[4];                                    // TODO(layout): not used here
	cRZString name;                                      // +0x04
	unsigned int type;                                   // +0x18
	int field_0x1c;
	float radius;                                        // +0x20
	char pad_0x24[0x28];                                 // TODO(layout): not used here
	float lifetime;                                      // +0x4c
	float delay;                                         // +0x50
	int maxCount;                                        // +0x54
	int field_0x58;
	float exclusiveRadius;                               // +0x5c
	char pad_0x60[0xc];                                  // TODO(layout): not used here
	std::vector<unsigned int> ignoredStates;             // +0x6c
	char pad_0x78[0xc];                                  // TODO(layout): not used here
	std::list<cRZString> automata;                       // +0x84
	cSC4ResponseCurve_00523500 strength;                          // +0x88
};
extern const char *gAttractorTableName_00523500;                  // 0xB09A3C

class cSC4AutomataScriptSystem_00523500
{
public:
	virtual void vfn_0x00_00523500(); virtual void vfn_0x04_00523500(); virtual void vfn_0x08_00523500(); virtual void vfn_0x0c_00523500(); virtual void vfn_0x10_00523500();
	virtual void vfn_0x14_00523500(); virtual void vfn_0x18_00523500(); virtual void vfn_0x1c_00523500(); virtual void vfn_0x20_00523500(); virtual void vfn_0x24_00523500();
	virtual void vfn_0x28_00523500(); virtual void vfn_0x2c_00523500(); virtual void vfn_0x30_00523500(); virtual void vfn_0x34_00523500(); virtual void vfn_0x38_00523500();
	virtual void vfn_0x3c_00523500();
	virtual tControllerTemplate_00523500 *CreateControllerTemplate_00523500(const cRZString &name, unsigned int type);   // +0x40
	virtual tControllerTemplate_00523500 *GetControllerTemplate_00523500(const cRZString &name);                         // +0x44

	bool ImportAttractorTemplates();
	bool ImportAutomata(int tableIndex, tControllerTemplate_00523500 *controller);
	bool ImportLifetime(int tableIndex, tControllerTemplate_00523500 *controller);
	bool ImportIgnoredStates(int tableIndex, tControllerTemplate_00523500 *controller);
	bool ImportExclusiveRadius(int tableIndex, tControllerTemplate_00523500 *controller);

	bool ImportGroups_00523500(int tableIndex, tControllerTemplate_00523500 *controller);         // 0x51F010
	bool ImportModels_00523500(int tableIndex, tControllerTemplate_00523500 *controller);         // 0x51CB40
	bool ImportBehaviorTable_00523500(int tableIndex, tControllerTemplate_00523500 *controller);  // 0x522860
	bool ImportEffectTriggerList_00523500(int tableIndex, tControllerTemplate_00523500 *controller);  // 0x51F2A0
	bool ImportFlags_00523500(int tableIndex, tControllerTemplate_00523500 *controller);          // 0x51C5D0
	bool ImportTimes_00523500(int tableIndex, tControllerTemplate_00523500 *controller);          // 0x51CBF0

	char pad_0x04[0x14];                                 // TODO(layout): not used here
	cRZAutoRefCount<cIGZLuaState_00523500> mLua;                  // +0x18
};

// Expanded in ImportAttractorTemplates; the out-of-line copy of ImportIgnoredStates is 0x51CD20.
// codegen-only: __forceinline on the four helpers, plain inline tested (two of them stay calls, 0.383)
__forceinline bool cSC4AutomataScriptSystem_00523500::ImportAutomata(int tableIndex, tControllerTemplate_00523500 *controller)
{
	std::list<cRZString> &automata = controller->automata;
	if (PushTableField_00523500(mLua, "automata", tableIndex))
	{
		ReadTableAsArray_00523500(mLua, automata, -1);
		mLua->Pop(1);
	}
	else
		automata.clear();
	return true;
}
__forceinline bool cSC4AutomataScriptSystem_00523500::ImportLifetime(int tableIndex, tControllerTemplate_00523500 *controller)
{
	controller->lifetime = 0.0f;
	GetTableNumber_00523500(mLua, "lifetime", controller->lifetime, tableIndex);
	controller->delay = 0.0f;
	GetTableNumber_00523500(mLua, "delay", controller->delay, tableIndex);
	return true;
}
__forceinline bool cSC4AutomataScriptSystem_00523500::ImportIgnoredStates(int tableIndex, tControllerTemplate_00523500 *controller)
{
	std::vector<unsigned int> &states = controller->ignoredStates;
	states.clear();
	if (PushTableField_00523500(mLua, "ignore_states", tableIndex))
	{
		ReadTableAsArray_00523500(mLua, states, -1);
		mLua->Pop(1);
	}
	return true;
}
__forceinline bool cSC4AutomataScriptSystem_00523500::ImportExclusiveRadius(int tableIndex, tControllerTemplate_00523500 *controller)
{
	controller->exclusiveRadius = 0.0f;
	GetTableNumber_00523500(mLua, "exclusive_radius", controller->exclusiveRadius, tableIndex);
	return true;
}

#pragma code_seg(".text$00523500")
bool cSC4AutomataScriptSystem_00523500::ImportAttractorTemplates()
{
	bool result = true;
	SCLuaTableRef_00523500 table(mLua, gAttractorTableName_00523500);
	for (table.Begin(); !table.done; table.Next())
	{
		cRZString name(mLua->ToString(-2));
		SCLuaTableRef_00523500 entry(mLua, -1);
		tControllerTemplate_00523500 *attractor = GetControllerTemplate_00523500(name);
		if (!attractor)
			attractor = CreateControllerTemplate_00523500(name, 0x6a1628ba);
		else if (attractor->type != 0x6a1628ba)
		{
			cRZString message;
			RZSprintf_00523500(message, "Couldn't create attractor template \"%s\", it already exists of type %d!", name.ToChar(), attractor->type);
		}
		attractor->name = name;
		GetTableNumber_00523500(mLua, "radius", attractor->radius, entry.index);

		cGameVector_00523500<tCurvePoint_00523500> curve;
		if (PushTableField_00523500(mLua, "strength", entry.index))
		{
			std::vector<float> values;
			ReadTableAsArray_00523500(mLua, values, -1);
			unsigned int count = values.size();
			if (count > 1)
			{
				curve.resize(count);
				float step = attractor->radius / (count - 1);
				float x = 0.0f;
				for (unsigned int i = 0; i < count; ++i)
				{
					curve[i].x = x;
					curve[i].y = values[i];
					x += step;
				}
			}
			else
			{
				curve.resize(2);
				curve[0].x = 0.0f;
				curve[0].y = values[0];
				curve[1].x = attractor->radius;
				curve[1].y = values[0];
			}
			mLua->Pop(1);
		}
		else
		{
			curve.resize(2);
			curve[0].x = 0.0f;
			curve[0].y = 100.0f;
			curve[1].x = attractor->radius;
			curve[1].y = 0.0f;
		}
		attractor->strength.SetResponseCurveData(curve);

		result = result
			&& ImportAutomata(entry.index, attractor)
			&& ImportGroups_00523500(entry.index, attractor)
			&& ImportModels_00523500(entry.index, attractor)
			&& ImportBehaviorTable_00523500(entry.index, attractor)
			&& ImportEffectTriggerList_00523500(entry.index, attractor)
			&& ImportLifetime(entry.index, attractor)
			&& ImportFlags_00523500(entry.index, attractor)
			&& ImportTimes_00523500(entry.index, attractor)
			&& ImportIgnoredStates(entry.index, attractor)
			&& ImportExclusiveRadius(entry.index, attractor);
		if (!GetTableNumber_00523500(mLua, "max_count", attractor->maxCount, entry.index))
			attractor->maxCount = 0;
	}
	mLua->Pop(1);
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
