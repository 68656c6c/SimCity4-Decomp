#include <string>
#include <vector>
#include "cRZString.h"
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

#pragma code_seg(".text$0066EE80")
int getVariantType_0066EE80(const cRZString &name)
{
	cRZString type(name);
	cRZString unused;
	type.LTrim();
	type.RTrim();
	type.MakeUpper();
	if (type.Strlen() > 0)
	{
		if (*type.ToChar() == 'U')
		{
			if (type == cRZString("UINT8"))
				return 2;
			if (type == cRZString("UINT16"))
				return 4;
			if (type == cRZString("UINT32"))
				return 6;
		}
		else if (*type.ToChar() == 'S')
		{
			if (type == cRZString("SINT8"))
				return 3;
			if (type == cRZString("SINT16"))
				return 5;
			if (type == cRZString("SINT32"))
				return 7;
			if (type == cRZString("SINT64"))
				return 9;
			if (type == cRZString("STRING"))
				return 0x800e;
		}
		else
		{
			if (type == cRZString("FLOAT32"))
				return 0xa;
			if (type == cRZString("BOOL"))
				return 1;
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
