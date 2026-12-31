// cRZString: copy of models/RZString.h plus Trim().
// Shared class model: cIGZString (GZCOM string interface, Scion order, overload groups reversed)
// and cRZString (cIGZString + std::string + refcount; ctors/dtor bound by address).
#include <string>
#include "gzcom.h"

#include <stdlib.h>
#include "cRZString.h"

extern "C" int __cdecl isalnum(int c);                          // 0x009EF70A
extern "C" int __cdecl isdigit(int c);                          // 0x009EF61D
unsigned long RZHexToULong_005C66B0(const char *text);                   // 0x0090FCEF

#pragma code_seg(".text$005C66B0")
// Converts the name of a key to its virtual key code (0 when unknown).
int __stdcall ConvertKeyStringToValue_005C66B0(cRZString &key)
{
	int value = 0;
	key.Trim();
	key.MakeLower();
	if (key.size() == 1 && isalnum(key[0]))
		value = key[0] - 0x20;
	else if (key.find("0x") == 0)
		value = RZHexToULong_005C66B0(key.c_str());
	else if (key.find_first_not_of("0123456789") == cRZString::npos)
		value = atoi(key.c_str());
	else if (key.find("numlock") != cRZString::npos)
		value = 0x90;
	else if (key.find("capslock") != cRZString::npos)
		value = 0x14;
	else if (key.find("scrolllock") != cRZString::npos)
		value = 0x91;
	else if (key.find("back") != cRZString::npos)
		value = 0x08;
	else if (key.find("tab") != cRZString::npos)
		value = 0x09;
	else if (key.find("return") != cRZString::npos || key.find("enter") != cRZString::npos)
		value = 0x0d;
	else if (key.find("pause") != cRZString::npos)
		value = 0x13;
	else if (key.find("break") != cRZString::npos || key.find("cancel") != cRZString::npos)
		value = 0x03;
	else if (key.find("esc") != cRZString::npos)
		value = 0x1b;
	else if (key.find("space") != cRZString::npos)
		value = 0x20;
	else if (key.find("pageup") != cRZString::npos)
		value = 0x21;
	else if (key.find("pagedown") != cRZString::npos)
		value = 0x22;
	else if (key.find("end") != cRZString::npos)
		value = 0x23;
	else if (key.find("home") != cRZString::npos)
		value = 0x24;
	else if (key.find("left") != cRZString::npos)
		value = 0x25;
	else if (key.find("up") != cRZString::npos)
		value = 0x26;
	else if (key.find("right") != cRZString::npos)
		value = 0x27;
	else if (key.find("down") != cRZString::npos)
		value = 0x28;
	else if (key.find("printscreen") != cRZString::npos)
		value = 0x2c;
	else if (key.find("insert") != cRZString::npos)
		value = 0x2d;
	else if (key.find("delete") != cRZString::npos)
		value = 0x2e;
	else if (key.find("help") != cRZString::npos)
		value = 0x2f;
	else if (key.find("`") == 0 || key.find("~") == 0)
		value = 0xc0;
	else if (key.find("-") == 0 || key.find("_") == 0)
		value = 0xbd;
	else if (key.find("=") == 0 || key.find("+") == 0)
		value = 0xbb;
	else if (key.find("[") == 0 || key.find("{") == 0)
		value = 0xdb;
	else if (key.find("]") == 0 || key.find("}") == 0)
		value = 0xdd;
	else if (key.find("\\") == 0 || key.find("|") == 0)
		value = 0xdc;
	else if (key.find(";") == 0 || key.find(":") == 0)
		value = 0xba;
	else if (key.find("'") == 0 || key.find("\"") == 0)
		value = 0xde;
	else if (key.find(",") == 0 || key.find("<") == 0)
		value = 0xbc;
	else if (key.find(".") == 0 || key.find(">") == 0)
		value = 0xbe;
	else if (key.find("/") == 0 || key.find("?") == 0)
		value = 0xbf;
	else if (key.find("f") == 0 && key.size() >= 2 && isdigit(key[1]))
	{
		key.erase(0, 1);
		key.Trim();
		value = atoi(key.c_str()) + 0x6f;
	}
	else if (key.find("numpad") != cRZString::npos)
	{
		key.erase(0, 6);
		key.Trim();
		if (key.size() != 0)
		{
			if (isdigit(key[0]))
				value = atoi(key.c_str());
			else if (key.find("*") != cRZString::npos)
				value = 0x6a;
			else if (key.find("+") != cRZString::npos)
				value = 0x6b;
			else if (key.find("-") != cRZString::npos)
				value = 0x6d;
			else if (key.find(".") != cRZString::npos)
				value = 0x6e;
			else if (key.find("/") != cRZString::npos)
				value = 0x6f;
		}
	}
	return value;
}
#pragma code_seg()
// @place 005C6610 ?find_first_not_of@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QBEIPBDI@Z
