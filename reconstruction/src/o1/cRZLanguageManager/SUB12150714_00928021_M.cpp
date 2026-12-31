// flags: o1
// near misses of dec/f18_lang.cpp; see the report
// cRZLanguageManager (vtables 0x00AD14A0 cIGZLanguageManager, 0x00AD1468
// cIGZSystemService at +4, 0x00AD1450 cRZUnknown at +8) and
// cRZLanguageUtility (vtable 0x00AD1250). Names and slot order from the
// gzcom-dll cIGZLanguageManager / cIGZLanguageUtility headers; layout inferred.
#include <set>
#include "cRZUnknown.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <locale.h>
#include <mbctype.h>
#include "cRZString.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cRZLanguageUtility.h"

class cRZLanguageManager : public cIGZLanguageManager, public cRZSystemService
{
public:
	cRZLanguageManager();
	virtual ~cRZLanguageManager();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();

	virtual bool AddAvailableLanguage(uint32_t languageID);
	virtual bool RemoveAvailableLanguage(uint32_t languageID);

	virtual uint32_t GetCurrentLanguage();
	virtual bool SetCurrentLanguage(uint32_t languageID);
	virtual bool CanSwitchToLanguage(uint32_t languageID);

	virtual uint32_t GetCurrentSystemLanguage();
	virtual uint32_t GetSystemLanguageFromLanguage(uint32_t languageID);
	virtual uint32_t GetLanguageFromSystemLanguage(uint32_t systemLanguage);
	virtual bool GetLanguageRuntimeLibraryName(cIGZString& name, uint32_t languageID);
	virtual bool GetNextAvailableLanguage(uint32_t& languageID);

	virtual bool GetLanguageDirectoryName(cIGZString& name, uint32_t languageID);
	virtual bool GetLanguageEnglishName(cIGZString& name, uint32_t languageID);
	virtual bool GetLanguageLocalName(cIGZString& name, uint32_t languageID);
	virtual bool GetLanguageIDFromLanguageEnglishName(cIGZString& name, uint32_t& languageID);
	virtual bool GetLanguageIDFromLanguageLocalName(cIGZString& name, uint32_t& languageID);
	virtual bool GetLanguageIDFromEitherEnglishOrLocalName(cIGZString& name, uint32_t& languageID);
	virtual bool GetLanguageEnglishNameFromLanguageID(cIGZString& name, uint32_t languageID);
	virtual bool GetLanguageLocalNameFromLanguageID(cIGZString& name, uint32_t languageID);
	virtual uint32_t GetLanguageIDAlias(uint32_t languageID);

	virtual bool GetISO639LanguageCodeFromLanguageID(cIGZString& name, uint32_t languageCode);
	virtual bool GetISO639LanguageIDFromLanguageCode(cIGZString& name, uint32_t& languageID);
	virtual bool GetISO3166CountryCodeFromCountryID(cIGZString& name, uint32_t countryID);
	virtual bool GetISO3166CountryIDFromCountryCode(cIGZString& name, uint32_t& countryCode);

	virtual uint32_t GetCurrentCountry();
	virtual bool SetCurrentCountry(uint32_t countryID);
	virtual uint32_t GetPrimaryLanguageForCountry(uint32_t countryID);
	virtual uint32_t GetDefaultCountryForLanguage(uint32_t countryID);
	virtual uint32_t GetCurrentSystemCountry();

	virtual bool CanSwitchToCountry(uint32_t countryID);

	virtual bool GetCountryEnglishName(cIGZString& name, uint32_t countryID);
	virtual bool GetCountryLocalName(cIGZString& name, uint32_t countryID);
	virtual bool GetCountryIDFromCountryEnglishName(cIGZString& name, uint32_t& countryID);
	virtual bool GetCountryIDFromCountryLocalName(cIGZString& name, uint32_t& countryID);

	virtual cIGZLanguageUtility* GetLanguageUtility(uint32_t languageID);
	virtual cIGZLanguageUtility* GetNewLanguageUtility(uint32_t languageID);

	virtual float GetExchangeRateForLocale(uint32_t locale);
	virtual void SetExchangeRateForLocale(float exchangeRate, uint32_t locale);
	virtual bool ConvertMoneyFromBaseToLocale(int32_t unknown1, int32_t* unknown2, uint32_t unknown3);
	virtual bool ConvertMoneyFromBaseToLocale(int64_t unknown1, int64_t* unknown2, uint32_t unknown3);
	virtual bool ConvertMoneyFromLocaleToLocale(int32_t unknown1, uint32_t unknown2, int32_t &unknown3, uint32_t unknown4);
	virtual bool ConvertMoneyFromLocaleToLocale(int64_t value, uint32_t from, int64_t* out, uint32_t to);

protected:
	uint32_t pad20;                      // +0x20
	std::set<uint32_t> availableLanguages;   // +0x24
	uint32_t currentLanguage;            // +0x30
	uint32_t currentCountry;             // +0x34
	cRZLanguageUtility utility;          // +0x38
};

#pragma code_seg(".text$00928021")
bool cRZLanguageManager::SetCurrentLanguage(uint32_t languageID)
{
	cRZString name;
	if (languageID == 0)
		languageID = 1;
	if (languageID == currentLanguage)
		return true;
	if (CanSwitchToLanguage(languageID)) {
		currentLanguage = languageID;
		utility.SetLanguage(languageID);
		if (GetLanguageRuntimeLibraryName(name, languageID)) {
			if (setlocale(LC_ALL, name.c_str()))
				_setmbcp(_MB_CP_LOCALE);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora
