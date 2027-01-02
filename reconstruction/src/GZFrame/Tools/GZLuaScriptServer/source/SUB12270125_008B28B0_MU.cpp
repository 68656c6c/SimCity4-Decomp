#include "cRZString.h"
int f104PathA_008B28B0(cRZString &s, cIGZString *out, bool flag);   // 0x0091A93D
#pragma code_seg(".text$008B28B0")
void SanitizeScriptName(cRZString *s)
{
	if (s->size() != 0)
	{
		if (*s == "=[C]")
			*s = "<internal>";
		else if ((*s)[0] == '@')
			s->erase(0, 1);
		f104PathA_008B28B0(*s, s, false);
	}
}
#pragma code_seg()
