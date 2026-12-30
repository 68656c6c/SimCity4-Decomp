// flags: o1
// cRZLanguageUtility_009284BA::MakeTimeString (vtable 0x00AD1250 slot 9).
// Types from RZLanguageManager.cpp (integrated class file).
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cRZLanguageUtility_009284BA
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GetDayName_009284BA(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetAbbrDayName_009284BA(uint8_t dayOfWeek, cIGZString& outString);
	virtual bool GetMonthName_009284BA(uint8_t month, cIGZString& outString);
	virtual bool GetAbbrMonthName_009284BA(uint8_t month, cIGZString& outString);
	virtual bool MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString& outString);
	virtual bool MakeDateString_009284BA(int32_t month, int32_t day, uint32_t year, cIGZString& outString, uint32_t dateFormat);
	virtual bool GetCurrencySymbol_009284BA(cIGZString& outString);
	virtual bool DoesCurrencySymbolPrecedeAmount_009284BA();
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount_009284BA();
	virtual bool GetThousandSeparator_009284BA(cIGZString& outString);
	virtual bool GetDecimalSeparator_009284BA(cIGZString& outString);
	virtual bool MakeMoneyString_009284BA(int64_t value, cIGZString& outString, cIGZString const* currencySymbol);
	virtual bool MakeFormattedMoneyString_009284BA(double value, cIGZString& outString, cIGZString const& format, cIGZString const* currencySymbol);
	virtual bool MakeNumberString_009284BA(int64_t value, cIGZString& outString);

	__forceinline void LoadCurrencySymbol_009284BA(cIGZString &dst, cIGZString const *currencySymbol)
	{
		if (currencySymbol)
			dst = *currencySymbol;
		else
			GetCurrencySymbol_009284BA(dst);
	}

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString space;        // +0x14 (non-breaking space between symbol and amount)
};

#pragma code_seg(".text$009284BA")
bool cRZLanguageUtility_009284BA::MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString &outString)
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
