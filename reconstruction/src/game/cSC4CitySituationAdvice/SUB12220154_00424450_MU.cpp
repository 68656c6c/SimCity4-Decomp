#include <vector>
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cSC4CitySituationAdvice.h"
#include "cISCLua.h"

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
bool OpenTableField_00424450(cISCLua *lua, const char *name, int index);          // 0x5FB6A0
bool ReadStrings_00424450(cISCLua *lua, StringVector_00424450 &strings, int index);        // 0x5FCE90
// The function-local static is written out by hand (guard, constructor, atexit) because the name cl gives the generated
// exit thunk (_$E2) already belongs to another address in the merged build.

extern "C" int __cdecl atexit(void (__cdecl *function)(void));
void __cdecl DestroyProgressText_00424450();              // 0xA7A300
extern unsigned gProgressTextInitialized_00424450;        // 0xB20DB8
extern cSC4AdviceString_00424450 gProgressText_00424450;           // 0xB20D98
extern cISCLua *gLua_00424450;   // 0xB43CE8
#pragma code_seg(".text$00424450")
cIGZString *cSC4CitySituationAdvice::GetProgressText(uint16_t index) const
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
		if (mTableRef != -2)
		{
			cISCLua *lua = gLua_00424450;
			if (lua)
			{
				int top = lua->GetTop();
				lua->GetRef(mTableRef);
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
	return &text;
}
#pragma code_seg()
