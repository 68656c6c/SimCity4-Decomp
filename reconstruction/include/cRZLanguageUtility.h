#ifndef SC4_CRZLANGUAGEUTILITY_H
#define SC4_CRZLANGUAGEUTILITY_H

#include "cIGZLanguageUtility.h"
#include "cRZString.h"

// The class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers.
class cRZLanguageUtility : public cIGZLanguageUtility
{
public:
	cRZLanguageUtility();      // 0x0092847C
	virtual ~cRZLanguageUtility();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00927C2A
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
	virtual bool MakeFormattedNumberString(double value, cIGZString& outString, cIGZString const& format);
	virtual void ConvertToLowerCase(cIGZString const& source, cIGZString& dest);
	virtual void ConvertToUpperCase(cIGZString const& source, cIGZString& dest);
	virtual int32_t CompareStrings(cIGZString const& s1, cIGZString const& s2, bool caseSensitive);
	virtual int32_t GetCharacterSetFromLanguage();
	virtual bool DoesLanguageUseCharacterSet(int32_t charSet);
	virtual uint8_t GetLanguageRoadDrivingSide();
	virtual uint32_t GetMeasurementSystem();
	virtual bool AreFirstAndLastNamesReversed();
	virtual uint32_t DoesLanguageUseInputMethodEditing();
	virtual bool DoesLanguageUseMultiByteCharacters();
	virtual void SetLanguage(uint32_t languageID);
	virtual void SetCountry(uint32_t countryID);

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString space;            // +0x14 (non-breaking space between symbol and amount)
};

#endif
