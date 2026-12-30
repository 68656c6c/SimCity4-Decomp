#include <string>
#include "cRZString.h"

void GetCityDirectory_00456860(cRZString &path);     // 0x00913DA6

extern const char *kCityFileExtension_00456860;      // 0x00B07EF0, points to ".sc4"

class cSC4App_00456860
{
public:
	bool DoLoadCityUI(cRZString &name);
};

#pragma code_seg(".text$00456860")
bool cSC4App_00456860::DoLoadCityUI(cRZString &name)
{
	GetCityDirectory_00456860(name);
	name = cRZString("SavedCity");
	name += kCityFileExtension_00456860;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
