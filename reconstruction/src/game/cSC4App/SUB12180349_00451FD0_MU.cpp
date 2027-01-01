#include <string>
#include <vector>
#include "cIGZLanguageManager.h"
#include "cSC4App.h"

cIGZLanguageManager *RZGetLanguageManager_00451FD0();   // 0x00913D7A

bool RZDirectoryExists_00451FD0(const cRZString &path);   // 0x0091B312 (takes a wildcard pattern here)

#pragma code_seg(".text$00451FD0")
void cSC4App::FindAndRegisterAllAvailableLanguages()
{
	cIGZLanguageManager *languageManager = RZGetLanguageManager_00451FD0();
	cRZString languagePath;
	cRZString pattern;
	cRZString directoryName;
	for (int language = 1; language < 0x2d; language++)
	{
		if (languageManager->GetLanguageDirectoryName(directoryName, language))
		{
			languagePath = cRZString(mDataDir + directoryName + '\\');
			pattern = cRZString(languagePath + "*.str*");
			if (RZDirectoryExists_00451FD0(pattern))
				languageManager->AddAvailableLanguage(language);
			else
			{
				pattern = cRZString(languagePath + "*.dat");
				if (RZDirectoryExists_00451FD0(pattern))
					languageManager->AddAvailableLanguage(language);
			}
		}
	}
}
#pragma code_seg()
