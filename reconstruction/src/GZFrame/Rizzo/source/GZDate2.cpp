// flags: o1
// cRZDate::DateString and cGZDate::DateString (declarations as in GZDate.cpp).
#include "gzcom.h"
#include "cRZString.h"
#include "cGZDate.h"


#pragma code_seg(".text$00912C79")
void cRZDate::DateString(cRZString &out, uint32_t format) const
{
	if (!format)
		format = 1;
	switch (format)
	{
	case 9:
		out.Sprintf("%4u.%u.%u", Year(), Month(), DayOfMonth());
		break;
	case 0xFFFFFFFF:
	case 0:
	case 1:
		out.Sprintf("%u/%u/%4u", Month(), DayOfMonth(), Year());
		break;
	case 15:
		out.Sprintf("%4u/%u/%u", Year(), Month(), DayOfMonth());
		break;
	case 7:
	case 8:
	case 14:
		out.Sprintf("%u-%u-%4u", DayOfMonth(), Month(), Year());
		break;
	case 3:
	case 4:
	case 10:
	case 11:
		out.Sprintf("%u.%u.%4u", DayOfMonth(), Month(), Year());
		break;
	case 2:
	case 5:
	case 6:
	case 13:
		out.Sprintf("%u/%u/%4u", DayOfMonth(), Month(), Year());
		break;
	default:
		out.Sprintf("%u/%u/%4u", DayOfMonth(), Month(), Year());
		break;
	}
}

#pragma code_seg(".text$00913245")
void cGZDate::DateString(cIGZString &out, uint32_t format) const
{
	cRZString text;
	cRZDate::DateString(text, format);
	out.Copy(text);
}

#pragma code_seg()
