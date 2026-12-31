// flags: o1
// cRZLanguageUtility::MakeTimeString (vtable 0x00AD1250 slot 9).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZLanguageUtility.h"

#pragma code_seg(".text$009284BA")
bool cRZLanguageUtility::MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString &outString)
{
	cRZString str;
	if (hour >= 24)
		hour %= 24;
	if (minute >= 60)
		minute %= 60;
	if (second >= 60)
		second %= 60;
	if (language == 1 || language == 42)
	{
		const char *ampm = hour < 12 ? "am" : "pm";
		if (hour == 0)
			hour = 12;
		else if (hour > 12)
			hour -= 12;
		if (second >= 0)
			str.Sprintf("%u:%.2u:%.2u %s", hour, minute, second, ampm);
		else if (minute >= 0)
			str.Sprintf("%u:%.2u %s", hour, minute, ampm);
		else
			str.Sprintf("%u %s", hour, ampm);
	}
	else switch (language) {
	case 8: case 9: case 36: case 39: case 40:
		if (second >= 0)
			str.Sprintf("%.2u.%.2u.%.2u", hour, minute, second);
		else if (minute >= 0)
			str.Sprintf("%.2u.%.2u", hour, minute);
		else
			str.Sprintf("%.2u:00", hour);
		break;
	case 5: case 28:
		if (second >= 0)
			str.Sprintf("%u.%.2u.%.2u", hour, minute, second);
		else if (minute >= 0)
			str.Sprintf("%u.%.2u", hour, minute);
		else
			str.Sprintf("%u:00", hour);
		break;
	case 2: case 3: case 4: case 10: case 16: case 29:
		if (second >= 0)
			str.Sprintf("%.2u:%.2u:%.2u", hour, minute, second);
		else if (minute >= 0)
			str.Sprintf("%.2u:%.2u", hour, minute);
		else
			str.Sprintf("%.2u:00", hour);
		break;
	case 6: case 7: case 11: case 12: case 13: case 14: case 15: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 30: case 31: case 32: case 33: case 34: case 35: case 37: case 38: case 41: case 43: case 44:
		if (second >= 0)
			str.Sprintf("%u:%.2u:%.2u", hour, minute, second);
		else if (minute >= 0)
			str.Sprintf("%u:%.2u", hour, minute);
		else
			str.Sprintf("%u:00", hour);
		break;
	default:
		if (second >= 0)
			str.Sprintf("%u:%.2u:%.2u", hour, minute, second);
		else if (minute >= 0)
			str.Sprintf("%u:%.2u", hour, minute);
		else
			str.Sprintf("%u:00", hour);
		break;
	}
	outString.FromChar(str.ToChar());
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
