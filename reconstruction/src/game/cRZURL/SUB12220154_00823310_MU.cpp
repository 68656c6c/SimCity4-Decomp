// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

int __cdecl IsHexDigit_00823000(int character);             // 0x009EF657
int __cdecl HexTextToInt_00823000(const char *digits);      // 0x0090FCEF

#pragma code_seg(".text$00823000")
bool DecodePercentEscapes_00823000(const cRZString &source, cRZString &result)
{
	cRZString decoded;
	const int length = source.size();
	for (int i = 0; i < length; ++i)
	{
		char character = source[i];
		if (character == '%' && i + 2 < length)
		{
			char digits[3];
			digits[0] = source[i + 1];
			digits[1] = source[i + 2];
			digits[2] = 0;
			if (IsHexDigit_00823000(digits[0]) && IsHexDigit_00823000(digits[1]))
				character = (char)HexTextToInt_00823000(digits);
			else
				character = ' ';
			decoded += character;
			i += 2;
		}
		else
			decoded += character;
	}
	result = decoded;
	return true;
}

#pragma code_seg(".text$00823310")
bool ConvertPathFromURLToLocalForm_00823000(const cRZString &source, cRZString &result)
{
	cRZString path(source);
	if (path.size() >= 3 && path[0] == '/' && path[2] == '|')
	{
		path[2] = ':';
		path.erase(0, 1);
	}
	DecodePercentEscapes_00823000(path, path);
	for (uint32_t i = 0; i < path.size(); i++)
	{
		if (path[i] == '/')
			path[i] = '\\';
	}
	result = path;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
