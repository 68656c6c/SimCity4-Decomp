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
#include "cRZLanguageManager.h"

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
