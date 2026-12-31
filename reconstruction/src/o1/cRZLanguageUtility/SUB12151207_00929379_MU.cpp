// flags: o1
// cRZLanguageUtility_00929379::MakeNumberString (vtable 0x00AD1250 slot 18).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cRZLanguageUtility_00929379
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GetDayName_00929379(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetAbbrDayName_00929379(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetMonthName_00929379(uint8_t month, cIGZString& outString);
	virtual bool GetAbbrMonthName_00929379(uint8_t month, cIGZString& outString);
	virtual bool MakeTimeString_00929379(int32_t hour, int32_t minute, int32_t second, cIGZString& outString);
	virtual bool MakeDateString_00929379(int32_t month, int32_t day, uint32_t year, cIGZString& outString, uint32_t dateFormat);
	virtual bool GetCurrencySymbol_00929379(cIGZString& outString);
	virtual bool DoesCurrencySymbolPrecedeAmount_00929379();
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount_00929379();
	virtual bool GetThousandSeparator_00929379(cIGZString& outString);
	virtual bool GetDecimalSeparator_00929379(cIGZString& outString);
	virtual bool MakeMoneyString_00929379(int64_t value, cIGZString& outString, cIGZString const* currencySymbol);
	virtual bool MakeFormattedMoneyString_00929379(double value, cIGZString& outString, cIGZString const& format, cIGZString const* currencySymbol);
	virtual bool MakeNumberString(int64_t value, cIGZString& outString);

	__forceinline void LoadCurrencySymbol_00929379(cIGZString &dst, cIGZString const *currencySymbol)
	{
		if (currencySymbol)
			dst = *currencySymbol;
		else
			GetCurrencySymbol_00929379(dst);
	}

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString space;        // +0x14 (non-breaking space between symbol and amount)
};

#pragma code_seg(".text$00929379")
bool cRZLanguageUtility_00929379::MakeNumberString(int64_t value, cIGZString &outString)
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
	GetThousandSeparator_00929379(separator);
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
