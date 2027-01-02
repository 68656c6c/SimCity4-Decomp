// flags: o1
// cHitMan::FilepathHasEmbeddedKey (original name, Mac builds): parse three 8-digit hex numbers out of a string (0x00938EC6).
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZString.h"
uint32_t __cdecl RZHexToULong_00938EC6(const char *s);   // 0x0090FCEF

class cHex124_00938EC6
{
public:
	bool FilepathHasEmbeddedKey(const cRZString &s, uint32_t *out);   // 0x00938EC6
};

#pragma code_seg(".text$00938EC6")
bool cHex124_00938EC6::FilepathHasEmbeddedKey(const cRZString &s, uint32_t *out)
{
	cRZString tmp_00938EC6(s);
	const char *p = tmp_00938EC6.c_str();
	uint32_t i = 0;
	uint32_t v1 = 0;
	uint32_t n = 0;
	for (; i < tmp_00938EC6.Strlen(); i++)
	{
		if (strchr("0123456789abcdefABCDEF", p[i]))
			n++;
		else
			n = 0;
		if (n == 8)
		{
			v1 = RZHexToULong_00938EC6(p + i - 7);
			break;
		}
	}
	if (!v1)
		return false;
	uint32_t v2 = 0;
	n = 0;
	for (; i < tmp_00938EC6.Strlen(); i++)
	{
		if (strchr("0123456789abcdefABCDEF", p[i]))
			n++;
		else
			n = 0;
		if (n == 8)
		{
			v2 = RZHexToULong_00938EC6(p + i - 7);
			break;
		}
	}
	if (!v2)
		return false;
	uint32_t v3 = 0;
	n = 0;
	for (; i < tmp_00938EC6.Strlen(); i++)
	{
		if (strchr("0123456789abcdefABCDEF", p[i]))
			n++;
		else
			n = 0;
		if (n == 8)
		{
			v3 = RZHexToULong_00938EC6(p + i - 7);
			break;
		}
	}
	if (!v3)
		return false;
	out[0] = v1;
	out[1] = v2;
	out[2] = v3;
	return true;
}
#pragma code_seg()
