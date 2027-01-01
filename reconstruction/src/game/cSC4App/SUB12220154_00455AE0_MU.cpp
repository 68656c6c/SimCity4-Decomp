// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "cSLString.h"
#include "cISC4City.h"
#include "cSC4App.h"

class cSC4WaitCursor_00455AE0   // TODO(layout): 4 bytes, only its constructor and destructor are used
{
public:
	cSC4WaitCursor_00455AE0(int param1, int param2, int param3, int param4);   // 0x005F9320
	~cSC4WaitCursor_00455AE0();                                                // 0x005F9360
	int field_0x00;
};

void ShowMessage_00455AE0(const cRZString &title, const cRZString &text);                     // 0x0078DD80
void GetFileNameFromPath_00455AE0(const cRZString &path, cRZString &fileName, bool extension);   // 0x0091A93D

#pragma code_seg(".text$00455AE0")
bool cSC4App::RequestSaveCity(bool showResult, bool param2)
{
	bool saved = false;
	cSC4WaitCursor_00455AE0 cursor(0, 1, 1, 1);
	if (mCity)
	{
		if (mCity->IsSaveDisabled())
		{
			cSLString title(0x6a231eaa, 0xaa666afd, true);
			cSLString text(0x6a231eaa, 0xca666b15, true);
			ShowMessage_00455AE0(title, text);
			return false;
		}
		cRZString path;
		mCity->GetCitySaveFilePath(path);
		if (!path.empty())
		{
			saved = SaveCity(path, param2);
			mCity->GetCitySaveFilePath(path);
			cRZString fileName;
			GetFileNameFromPath_00455AE0(path, fileName, true);
			if (saved)
			{
				if (showResult)
				{
					cSLString title(0x6a231eaa, 0x2a56cda8, true);
					cSLString text(0x6a231eaa, 0x2a56ce36, true);
					text += " (" + fileName + ")";
					ShowMessage_00455AE0(title, text);
				}
			}
			else
			{
				cSLString title(0x6a231eaa, 0x2a56cda8, true);
				cSLString text(0x6a231eaa, 0x4a56ce71, true);
				text += " (" + fileName + ")";
				ShowMessage_00455AE0(title, text);
			}
		}
	}
	return saved;
}
#pragma code_seg()
