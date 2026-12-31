// flags: o1
// The case label 0xffffffff next to 0 and 1: the binary tests the language in two parts, split at 14 (0092872B). cl does
// that only with one more label from 0x80000000 up: without it it makes one table up to 35 (1092 B), and 36, 37, 100, 255,
// 0xffff and 0x7fffffff split elsewhere. The label leads to the same text as the default, so no test of its own shows and
// its value is not known; 0xffffffff is the "none" value of the language manager (cRZLanguageManager::
// GetCurrentSystemCountry returns it).
// cRZLanguageUtility::MakeDateString (vtable 0x00AD1250 slot 10).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cRZLanguageUtility
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GetDayName(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetAbbrDayName(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetMonthName(uint8_t month, cIGZString& outString);
	virtual bool GetAbbrMonthName(uint8_t month, cIGZString& outString);
	virtual bool MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString& outString);
	virtual bool MakeDateString(int32_t month, int32_t day, uint32_t year, cIGZString& outString, uint32_t dateFormat);
	virtual bool GetCurrencySymbol(cIGZString& outString);
	virtual bool DoesCurrencySymbolPrecedeAmount();
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount();
	virtual bool GetThousandSeparator(cIGZString& outString);
	virtual bool GetDecimalSeparator(cIGZString& outString);
	virtual bool MakeMoneyString(int64_t value, cIGZString& outString, cIGZString const* currencySymbol);
	virtual bool MakeFormattedMoneyString(double value, cIGZString& outString, cIGZString const& format, cIGZString const* currencySymbol);
	virtual bool MakeNumberString(int64_t value, cIGZString& outString);

	__forceinline void LoadCurrencySymbol(cIGZString &dst, cIGZString const *currencySymbol)
	{
		if (currencySymbol)
			dst = *currencySymbol;
		else
			GetCurrencySymbol(dst);
	}

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString space;        // +0x14 (non-breaking space between symbol and amount)
};

#pragma code_seg(".text$00928699")
bool cRZLanguageUtility::MakeDateString(int32_t month, int32_t day, uint32_t year, cIGZString &outString, uint32_t dateFormat)
{
	cRZString text;
	cRZString monthName;
	cRZString abbrMonthName;
	if (dateFormat != 0 && dateFormat != 1)
	{
		GetMonthName(month, monthName);
		GetAbbrMonthName(month, abbrMonthName);
	}
	cRZString yearText;
	if (year < 100)
		yearText.Sprintf("%02u", year);
	else if (year < 1000)
		yearText.Sprintf("%03u", year);
	else if (year < 10000)
		yearText.Sprintf("%04u", year);
	else
		yearText.Sprintf("%05u", year);
	switch (language)
	{
	case 7: case 8: case 9: case 14:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%u-%u-%s", day, month, yearText.ToChar()); break;
		case 1: text.Sprintf("%u-%s", month, yearText.ToChar()); break;
		case 2: text.Sprintf("%u %s, %s", day, monthName.c_str(), yearText.ToChar()); break;
		case 3: text.Sprintf("%s %s", monthName.c_str(), yearText.ToChar()); break;
		case 4: text.Sprintf("%u %s., %s", day, abbrMonthName.c_str(), yearText.ToChar()); break;
		case 5: text.Sprintf("%s. %s", abbrMonthName.c_str(), yearText.ToChar()); break;
		default: return false;
		}
		break;
	case 4: case 10: case 11: case 16:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%u.%u.%s", day, month, yearText.ToChar()); break;
		case 1: text.Sprintf("%u.%s", month, yearText.ToChar()); break;
		case 2: text.Sprintf("%u %s, %s", day, monthName.c_str(), yearText.ToChar()); break;
		case 3: text.Sprintf("%s %s", monthName.c_str(), yearText.ToChar()); break;
		case 4: text.Sprintf("%u %s., %s", day, abbrMonthName.c_str(), yearText.ToChar()); break;
		case 5: text.Sprintf("%s. %s", abbrMonthName.c_str(), yearText.ToChar()); break;
		default: return false;
		}
		break;
	case 15:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%s/%u/%u", yearText.ToChar(), month, day); break;
		case 1: text.Sprintf("%s/%u", yearText.ToChar(), month); break;
		case 2: text.Sprintf("%s.%s.%u", yearText.ToChar(), monthName.c_str(), day); break;
		case 3: text.Sprintf("%s.%s", yearText.ToChar(), monthName.c_str()); break;
		case 4: text.Sprintf("%s.%s.%u", yearText.ToChar(), abbrMonthName.c_str(), day); break;
		case 5: text.Sprintf("%s.%s", yearText.ToChar(), abbrMonthName.c_str()); break;
		default: return false;
		}
		break;
	case 17: case 18:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%s-%u-%u", yearText.ToChar(), month, day); break;
		case 1: text.Sprintf("%s-%u", yearText.ToChar(), month); break;
		case 2: text.Sprintf("%s %s %u", yearText.ToChar(), monthName.c_str(), day); break;
		case 3: text.Sprintf("%s %s", yearText.ToChar(), monthName.c_str()); break;
		case 4: text.Sprintf("%s %s %u", yearText.ToChar(), abbrMonthName.c_str(), day); break;
		case 5: text.Sprintf("%s %s", yearText.ToChar(), abbrMonthName.c_str()); break;
		default: return false;
		}
		break;
	case 0:
	case 1:
	case 0xffffffff:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%u/%u/%s", month, day, yearText.ToChar()); break;
		case 1: text.Sprintf("%u/%s", month, yearText.ToChar()); break;
		case 2: text.Sprintf("%s %u, %s", monthName.c_str(), day, yearText.ToChar()); break;
		case 3: text.Sprintf("%s %s", monthName.c_str(), yearText.ToChar()); break;
		case 4: text.Sprintf("%s. %u, %s", abbrMonthName.c_str(), day, yearText.ToChar()); break;
		case 5: text.Sprintf("%s. %s", abbrMonthName.c_str(), yearText.ToChar()); break;
		default: return false;
		}
		break;
	case 2: case 3: case 5: case 6: case 13: case 19: case 35:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%u/%u/%s", day, month, yearText.ToChar()); break;
		case 1: text.Sprintf("%u/%s", month, yearText.ToChar()); break;
		case 2: text.Sprintf("%u %s, %s", day, monthName.c_str(), yearText.ToChar()); break;
		case 3: text.Sprintf("%s %s", monthName.c_str(), yearText.ToChar()); break;
		case 4: text.Sprintf("%u %s., %s", day, abbrMonthName.c_str(), yearText.ToChar()); break;
		case 5: text.Sprintf("%s. %s", abbrMonthName.c_str(), yearText.ToChar()); break;
		default: return false;
		}
		break;
	case 20:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%s-%u-%u", yearText.ToChar(), month, day); break;
		case 1: text.Sprintf("%s-%u", yearText.ToChar(), month); break;
		case 2: text.Sprintf("%s %s %u", yearText.ToChar(), monthName.c_str(), day); break;
		case 3: text.Sprintf("%s %s", yearText.ToChar(), monthName.c_str()); break;
		case 4: text.Sprintf("%s %s %u", yearText.ToChar(), abbrMonthName.c_str(), day); break;
		case 5: text.Sprintf("%s %s", yearText.ToChar(), abbrMonthName.c_str()); break;
		default: return false;
		}
		break;
	default:
		switch (dateFormat)
		{
		case 0: text.Sprintf("%u/%u/%s", month, day, yearText.ToChar()); break;
		case 1: text.Sprintf("%u/%s", month, yearText.ToChar()); break;
		case 2: text.Sprintf("%s %u, %s", monthName.c_str(), day, yearText.ToChar()); break;
		case 3: text.Sprintf("%s %s", monthName.c_str(), yearText.ToChar()); break;
		case 4: text.Sprintf("%s. %u, %s", abbrMonthName.c_str(), day, yearText.ToChar()); break;
		case 5: text.Sprintf("%s. %s", abbrMonthName.c_str(), yearText.ToChar()); break;
		default: return false;
		}
		break;
	}
	outString.FromChar(text.ToChar());
	return true;
}
#pragma code_seg()
