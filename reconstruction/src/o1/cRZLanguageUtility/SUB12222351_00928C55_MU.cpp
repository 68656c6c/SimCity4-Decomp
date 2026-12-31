// flags: o1
// cRZLanguageManager (vtables 0x00AD14A0 cIGZLanguageManager_00928C55, 0x00AD1468
// cIGZSystemService at +4, 0x00AD1450 cRZUnknown at +8) and
// cRZLanguageUtility (vtable 0x00AD1250). Names and slot order from the
// gzcom-dll cIGZLanguageManager_00928C55 / cIGZLanguageUtility headers; layout inferred.
#include <set>
#include "cRZUnknown.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <locale.h>
#include <mbctype.h>
#include "cRZString.h"
#include "cIGZLanguageUtility.h"
#include "cRZLanguageUtility.h"

extern "C" char *__cdecl strchr(const char *s, int c);

// Formats value with the first float conversion of format ("%f", "%e", ...;
// "%%" is a literal percent): the text before and after the conversion is
// copied around the locale's money string, whose digits are replaced by the
// formatted (unsigned, thousands-grouped) number.
#pragma code_seg(".text$00928C55")
bool cRZLanguageUtility::MakeFormattedMoneyString(double value, cIGZString &outString, cIGZString const &format, cIGZString const *currencySymbol)
{
	outString.Erase(0, (uint32_t)-1);
	cRZString prefix;
	cRZString spec;
	cRZString suffix;
	uint32_t length = format.Strlen();
	uint32_t pos = format.Find("%", 0, true);
	while (pos != (uint32_t)-1 && pos < length - 2 && format.ToChar()[pos + 1] == '%')
		pos = format.Find("%", pos + 2, true);
	if (pos == (uint32_t)-1)
		return false;

	if (pos > 0)
		prefix.FromChar(format.ToChar(), pos);
	spec.FromChar(format.ToChar() + pos);
	uint32_t end = spec.find_first_of("fegEGcCdiouxXnpsSlLIh", 0);
	if (end == (uint32_t)-1)
		return false;
	if (!strchr("fegEG", spec.ToChar()[end]))
		return false;
	end++;
	suffix.FromChar(spec.ToChar() + end);
	spec.Erase(end, (uint32_t)-1);

	uint32_t percent = 0;
	while ((percent = prefix.Find("%%", percent + 1, true)) != (uint32_t)-1)
		prefix.Erase(percent, 1);
	percent = 0;
	while ((percent = suffix.Find("%%", percent + 1, true)) != (uint32_t)-1)
		suffix.Erase(percent, 1);

	cRZString number;
	number.Sprintf(spec.ToChar(), value > 0.0 ? value : -value);
	cRZString separator;
	GetThousandSeparator(separator);
	if (!separator.empty())
	{
		int digitsEnd = number.find_first_not_of("0123456789 ", 0);
		if (digitsEnd == -1)
			digitsEnd = number.Strlen();
		for (int at = digitsEnd - 3; at > 0; at -= 3)
		{
			if (number.ToChar()[at - 1] == ' ')
				break;
			number.Insert(at, separator);
		}
	}

	cRZString money;
	bool made;
	if (value < 0.0)
		made = MakeMoneyString(-1, money, currencySymbol);
	else
		made = MakeMoneyString(1, money, currencySymbol);
	if (!made)
		return false;
	outString.Append(prefix);
	uint32_t digit = money.Find("1", 0, true);
	money.Replace(digit, number.ToChar(), 1);
	outString.Append(money);
	outString.Append(suffix);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
