// flags: o1
// cRZLanguageUtility::MakeMoneyString (vtable 0x00AD1250 slot 16).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZLanguageUtility.h"

#pragma code_seg(".text$0092901A")
bool cRZLanguageUtility::MakeMoneyString(int64_t value, cIGZString &outString, cIGZString const *currencySymbol)
{
	cRZString digits;
	cRZString separator(",");
	cRZString grouped;
	cRZString amount;
	cRZString symbol;
	cRZString minus("-");
	cRZString result;
	bool negative = value < 0;
	if (negative)
		value = -value;
	digits.Sprintf("%lld", value);
	GetThousandSeparator(separator);
	int total = digits.size();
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
	if (DoesCurrencySymbolPrecedeAmount())
	{
		if (currencySymbol)
			static_cast<cIGZString &>(amount) = *currencySymbol;
		else
			GetCurrencySymbol(amount);
		if (IsSpaceBetweenCurrencySymbolAndAmount())
			amount.append(space);
		amount.append(grouped);
	}
	else
	{
		amount = grouped;
		if (IsSpaceBetweenCurrencySymbolAndAmount())
			amount.append(space);
		if (currencySymbol)
			static_cast<cIGZString &>(symbol) = *currencySymbol;
		else
			GetCurrencySymbol(symbol);
		amount.append(symbol);
	}
	if (negative)
	{
		switch (language)
		{
		case 8:
		case 12:
			if (currencySymbol)
				static_cast<cIGZString &>(result) = *currencySymbol;
			else
				GetCurrencySymbol(result);
			result.append(space);
			result.append(minus);
			result.append(grouped);
			break;
		case 10:
			if (currencySymbol)
				static_cast<cIGZString &>(result) = *currencySymbol;
			else
				GetCurrencySymbol(result);
			result.append(minus);
			result.append(grouped);
			break;
		default:
			result = minus + amount;
			break;
		}
	}
	else
		result = amount;
	outString.FromChar(result.ToChar());
	return true;
}
#pragma code_seg()
