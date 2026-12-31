#include <vector>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cIGZLua_00424450
{
public:
	virtual void vfn_0x00_00424450(); virtual void vfn_0x04_00424450(); virtual void vfn_0x08_00424450(); virtual void vfn_0x0c_00424450();
	virtual void vfn_0x10_00424450(); virtual void vfn_0x14_00424450();
	virtual int GetTop();   // +0x18
	virtual void SetTop(int top);   // +0x1C
	virtual void vfn_0x20_00424450(); virtual void vfn_0x24_00424450(); virtual void vfn_0x28_00424450(); virtual void vfn_0x2c_00424450();
	virtual void vfn_0x30_00424450(); virtual void vfn_0x34_00424450(); virtual void vfn_0x38_00424450(); virtual void vfn_0x3c_00424450();
	virtual void vfn_0x40_00424450(); virtual void vfn_0x44_00424450(); virtual void vfn_0x48_00424450(); virtual void vfn_0x4c_00424450();
	virtual void vfn_0x50_00424450(); virtual void vfn_0x54_00424450(); virtual void vfn_0x58_00424450(); virtual void vfn_0x5c_00424450();
	virtual void vfn_0x60_00424450(); virtual void vfn_0x64_00424450(); virtual void vfn_0x68_00424450(); virtual void vfn_0x6c_00424450();
	virtual void vfn_0x70_00424450(); virtual void vfn_0x74_00424450(); virtual void vfn_0x78_00424450(); virtual void vfn_0x7c_00424450();
	virtual void vfn_0x80_00424450(); virtual void vfn_0x84_00424450(); virtual void vfn_0x88_00424450(); virtual void vfn_0x8c_00424450();
	virtual void vfn_0x90_00424450(); virtual void vfn_0x94_00424450(); virtual void vfn_0x98_00424450(); virtual void vfn_0x9c_00424450();
	virtual void vfn_0xa0_00424450(); virtual void vfn_0xa4_00424450(); virtual void vfn_0xa8_00424450();
	virtual void PushReference(int reference);   // +0xAC
};
class cSLString_00424450 : public cRZString
{
public:
	cSLString_00424450();                                          // 0x603000
	virtual ~cSLString_00424450();
	void SetScriptText(const char *text, unsigned length);   // 0x4179F0
	bool Load(bool a, bool b);                            // 0x603300
	bool ConvertTokens(bool a, bool b);                   // 0x602FB0
	cRZString &SetText(const cRZString &text);            // 0x424380
	char pad_0x14[0xc];
};
// The local static's own type: 0x603000 is its base constructor, its vftable is 0xA812F8.
class cSC4AdviceString_00424450 : public cSLString_00424450
{
public:
	cSC4AdviceString_00424450() {}
	virtual ~cSC4AdviceString_00424450() {}
};
typedef std::vector<cRZString> StringVector_00424450;
bool OpenTableField_00424450(cIGZLua_00424450 *lua, const char *name, int index);          // 0x5FB6A0
bool ReadStrings_00424450(cIGZLua_00424450 *lua, StringVector_00424450 &strings, int index);        // 0x5FCE90
// The function-local static is written out by hand (guard, constructor, atexit) because the name cl gives the generated
// exit thunk (_$E2) already belongs to another address in the merged build.

extern "C" int __cdecl atexit(void (__cdecl *function)(void));
void __cdecl DestroyProgressText_00424450();              // 0xA7A300
extern unsigned gProgressTextInitialized_00424450;        // 0xB20DB8
extern cSC4AdviceString_00424450 gProgressText_00424450;           // 0xB20D98
extern cIGZLua_00424450 *gLua_00424450;   // 0xB43CE8
class cSC4CitySituationAdvice_00424450
{
public:
	cSC4AdviceString_00424450 &GetProgressText(unsigned short index);
	char pad_0x0[0x198];
	int scriptReference;    // +0x198
};
#pragma code_seg(".text$00424450")
cSC4AdviceString_00424450 &cSC4CitySituationAdvice_00424450::GetProgressText(unsigned short index)
{
	if (!(gProgressTextInitialized_00424450 & 1))
	{
		gProgressTextInitialized_00424450 |= 1;
		new (&gProgressText_00424450) cSC4AdviceString_00424450;
		atexit(DestroyProgressText_00424450);
	}
	cSC4AdviceString_00424450 &text = gProgressText_00424450;
	static_cast<std::string &>(text) = std::string();
	if (index > 0)
	{
		--index;
		if (scriptReference != -2)
		{
			cIGZLua_00424450 *lua = gLua_00424450;
			if (lua)
			{
				int top = lua->GetTop();
				lua->PushReference(scriptReference);
				int field = lua->GetTop();
				if (field != top && OpenTableField_00424450(lua, "progress_text", field))
				{
					StringVector_00424450 strings;
					ReadStrings_00424450(lua, strings, -1);
					if (strings.size() <= index)
						index = 0;
					if (index < strings.size())
					{
						text.SetScriptText(strings[index].ToChar(), strings[index].size());
						if (!text.Load(true, true))
						{
							text.SetText(strings[index]);
							text.ConvertTokens(false, true);
						}
					}
				}
				lua->SetTop(top);
			}
		}
	}
	return text;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
