#ifndef SC4_CRZLANGUAGEMANAGER_H
#define SC4_CRZLANGUAGEMANAGER_H
// cRZLanguageManager, from src/o1/cRZLanguageManager/RZLanguageManager.cpp

#include <list>
#include <set>
#include "gzcom.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZString.h"
#include "cRZLanguageUtility.h"
#include "cRZSystemService.h"

class cRZLanguageManager : public cIGZLanguageManager, public cRZSystemService
{
public:
	void GetAllAvailableLanguages(std::list<uint32_t> &languages);
	cRZLanguageManager();
	virtual ~cRZLanguageManager();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();

	virtual void AddAvailableLanguage(uint32_t languageID);
	virtual uint32_t RemoveAvailableLanguage(uint32_t languageID);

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
	virtual bool ConvertMoneyFromLocaleToLocale(int32_t value, uint32_t from, int32_t &out, uint32_t to);
	virtual bool ConvertMoneyFromLocaleToLocale(int64_t value, uint32_t from, int64_t* out, uint32_t to);

protected:
	uint32_t pad20;                      // +0x20
	std::set<uint32_t> availableLanguages;   // +0x24
	uint32_t currentLanguage;            // +0x30
	uint32_t currentCountry;             // +0x34
	cRZLanguageUtility utility;          // +0x38
};

#endif
