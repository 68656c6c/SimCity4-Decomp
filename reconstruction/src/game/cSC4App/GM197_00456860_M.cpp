#include <string>
#include "cSC4App.h"

void GetCityDirectory_00456860(cRZString &path);     // 0x00913DA6

extern const char *kCityFileExtension_00456860;      // 0x00B07EF0, points to ".sc4"

#pragma code_seg(".text$00456860")
bool cSC4App::DoLoadCityUI(cRZString &name)
{
	GetCityDirectory_00456860(name);
	name = cRZString("SavedCity");
	name += kCityFileExtension_00456860;
	return true;
}
#pragma code_seg()
