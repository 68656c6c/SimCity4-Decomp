// flags: o1
// cRZLanguageUtility::MakeNumberString (vtable 0x00AD1250 slot 18).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZLanguageUtility.h"

#pragma code_seg(".text$00929379")
bool cRZLanguageUtility::MakeNumberString(int64_t value, cIGZString &outString)
{
	cRZString digits;
	cRZString separator(',', 1);
	cRZString grouped;
	cRZString unused;
	cRZString minus('-', 1);
	cRZString result;
	bool negative = value < 0;
	if (negative)
		value = -value;
	digits.Sprintf("%lld", value);
	GetThousandSeparator(separator);
	int total = digits.Strlen();
	int remaining = total;
	while (remaining > 3)
	{
		int count = remaining % 3;
		if (count == 0)
			count = 3;
		grouped.append(digits.Mid(total - remaining, count));
		grouped.append(separator);
		remaining -= count;
	}
	grouped.append(digits.Right(remaining));
	if (negative)
	{
		switch (language)
		{
		case 1: case 2: case 3: case 4: case 5:
		case 6: case 7: case 8: case 9: case 10:
		case 12: case 13:
		case 15: case 16: case 17: case 18: case 19: case 20:
			result = minus + grouped;
			break;
		case 11:
			result = grouped + minus;
			break;
		}
	}
	else
		result = grouped;
	outString.FromChar(result.ToChar());
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
