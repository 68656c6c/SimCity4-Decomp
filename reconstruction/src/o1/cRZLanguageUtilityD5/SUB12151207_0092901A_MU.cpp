// flags: o1
// cRZLanguageUtility_0092901A::MakeMoneyString (vtable 0x00AD1250 slot 16).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cRZLanguageUtility_0092901A
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GetDayName_0092901A(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetAbbrDayName_0092901A(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetMonthName_0092901A(uint8_t month, cIGZString& outString);
	virtual bool GetAbbrMonthName_0092901A(uint8_t month, cIGZString& outString);
	virtual bool MakeTimeString_0092901A(int32_t hour, int32_t minute, int32_t second, cIGZString& outString);
	virtual bool MakeDateString_0092901A(int32_t month, int32_t day, uint32_t year, cIGZString& outString, uint32_t dateFormat);
	virtual bool GetCurrencySymbol_0092901A(cIGZString& outString);
	virtual bool DoesCurrencySymbolPrecedeAmount_0092901A();
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount_0092901A();
	virtual bool GetThousandSeparator_0092901A(cIGZString& outString);
	virtual bool GetDecimalSeparator_0092901A(cIGZString& outString);
	virtual bool MakeMoneyString(int64_t value, cIGZString& outString, cIGZString const* currencySymbol);

	__forceinline void LoadCurrencySymbol_0092901A(cIGZString &dst, cIGZString const *currencySymbol)
	{
		if (currencySymbol)
			dst = *currencySymbol;
		else
			GetCurrencySymbol_0092901A(dst);
	}

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString space;        // +0x14 (non-breaking space between symbol and amount)
};

#pragma code_seg(".text$0092901A")
bool cRZLanguageUtility_0092901A::MakeMoneyString(int64_t value, cIGZString &outString, cIGZString const *currencySymbol)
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
	GetThousandSeparator_0092901A(separator);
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
	if (DoesCurrencySymbolPrecedeAmount_0092901A())
	{
		if (currencySymbol)
			static_cast<cIGZString &>(amount) = *currencySymbol;
		else
			GetCurrencySymbol_0092901A(amount);
		if (IsSpaceBetweenCurrencySymbolAndAmount_0092901A())
			amount.append(space);
		amount.append(grouped);
	}
	else
	{
		amount = grouped;
		if (IsSpaceBetweenCurrencySymbolAndAmount_0092901A())
			amount.append(space);
		if (currencySymbol)
			static_cast<cIGZString &>(symbol) = *currencySymbol;
		else
			GetCurrencySymbol_0092901A(symbol);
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
				GetCurrencySymbol_0092901A(result);
			result.append(space);
			result.append(minus);
			result.append(grouped);
			break;
		case 10:
			if (currencySymbol)
				static_cast<cIGZString &>(result) = *currencySymbol;
			else
				GetCurrencySymbol_0092901A(result);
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
// submitted: noratheexplora
