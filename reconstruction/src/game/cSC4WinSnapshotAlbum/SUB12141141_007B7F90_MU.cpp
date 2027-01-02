#include <string.h>
#include "cGZDate.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4Nation.h"
#include "cISC4Region.h"
#include "cISC4Simulator.h"
#include "cRZDate.h"
#include "cSC4WinSnapshotAlbum.h"

bool IsStringValid_007B7F90(const void *text, uint32_t length, int codePage);   // 0x00910928
void SC4SanitizeFileName_007B7F90(const cIGZString &name, cIGZString &result);   // 0x005F9BF0
void SC4LimitStringLength_007B7F90(const cIGZString &source, cIGZString &result, uint32_t length);   // 0x005F8970
bool MakeFileNameValid_007B7F90(const cRZString &name, cRZString &result, const cRZString *replacement);   // 0x0091917D
bool RZMakeTempFileName_007B7F90(const cIGZString &directory, cIGZString &path, const cIGZString *extension);   // 0x0091A686
cIGZLanguageManager *RZGetLanguageManager_007B7F90();   // 0x00913D7A
extern cISC4City *DAT_00b43cec_007B7F90;
extern cISC4App *DAT_00b43c94_007B7F90;
extern cISC4Simulator *DAT_00b43d5c_007B7F90;
extern const char *DAT_00b0dbdc_007B7F90;   // extension of the pictures

#pragma intrinsic(strlen)
// The name is made of the name of the city or region and of the date in the game.
#pragma code_seg(".text$007B7F90")
bool cSC4WinSnapshotAlbum::GetNewTempFileName(const cRZString &directory, cRZString &file)
{
	cRZString name;
	cRZString validName;
	cRZString dateText;
	cRZString extension(DAT_00b0dbdc_007B7F90);
	if (DAT_00b43cec_007B7F90)
		DAT_00b43cec_007B7F90->GetCityName(name);
	else
		static_cast<cIGZString &>(name) = *DAT_00b43c94_007B7F90->GetNation()->GetActiveRegion()->GetName();
	if (name.size() > 0x20)
	{
		name.erase(name.begin() + 0x20, name.end());
		while (!name.empty())
		{
			if (IsStringValid_007B7F90(name.begin(), name.size(), -2))
				break;
			name.erase(name.size() - 1, 1);
		}
	}
	SC4SanitizeFileName_007B7F90(name, validName);
	SC4LimitStringLength_007B7F90(validName, validName, 0x30);
	cISC4Simulator *simulator = DAT_00b43d5c_007B7F90;
	if (simulator)
	{
		cIGZLanguageUtility *language = RZGetLanguageManager_007B7F90()->GetLanguageUtility(0);
		if (language)
		{
			cIGZDate *today = simulator->GetSimDate();
			cGZDate start;
			simulator->GetSimStartDate(start);
			int32_t years = today->Year() - start.Year();
			while (years > 10000)
				years -= 10000;
			language->MakeDateString(today->Month(), today->DayOfMonth(), years, dateText, 4);
		}
	}
	file = validName;
	file += '-';
	file += dateText;
	MakeFileNameValid_007B7F90(file, file, 0);
	if (RZMakeTempFileName_007B7F90(directory, file, &extension))
	{
		file.erase(0, directory.size());
		return true;
	}
	return false;
}
#pragma code_seg()
