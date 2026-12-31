// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cSLString.h"

class cSC4WaitCursor_00455AE0   // TODO(layout): 4 bytes, only its constructor and destructor are used
{
public:
	cSC4WaitCursor_00455AE0(int param1, int param2, int param3, int param4);   // 0x005F9320
	~cSC4WaitCursor_00455AE0();                                                // 0x005F9360
	int field_0x00;
};

void ShowMessage_00455AE0(const cRZString &title_00455AE0, const cRZString &text);                     // 0x0078DD80
void GetFileNameFromPath_00455AE0(const cRZString &path, cRZString &fileName, bool extension);   // 0x0091A93D

#define SLOT_00455AE0(n) virtual void vfn_##n();
#define SLOT4_00455AE0(n) SLOT_00455AE0(n##0) SLOT_00455AE0(n##4) SLOT_00455AE0(n##8) SLOT_00455AE0(n##c)
class cSC4City_00455AE0
{
public:
	SLOT4_00455AE0(0x0) SLOT4_00455AE0(0x1) SLOT_00455AE0(0x20) SLOT_00455AE0(0x24)
	virtual bool GetSavePath(cRZString &path);   // +0x28
	SLOT_00455AE0(0x2c)
	SLOT4_00455AE0(0x3) SLOT4_00455AE0(0x4) SLOT4_00455AE0(0x5) SLOT4_00455AE0(0x6) SLOT4_00455AE0(0x7) SLOT4_00455AE0(0x8) SLOT4_00455AE0(0x9) SLOT4_00455AE0(0xa) SLOT4_00455AE0(0xb)
	SLOT4_00455AE0(0xc) SLOT4_00455AE0(0xd) SLOT4_00455AE0(0xe) SLOT4_00455AE0(0xf) SLOT4_00455AE0(0x10) SLOT4_00455AE0(0x11) SLOT4_00455AE0(0x12) SLOT4_00455AE0(0x13)
	SLOT4_00455AE0(0x14) SLOT4_00455AE0(0x15) SLOT4_00455AE0(0x16) SLOT4_00455AE0(0x17) SLOT4_00455AE0(0x18) SLOT4_00455AE0(0x19) SLOT_00455AE0(0x1a0)
	virtual bool vfn_0x1a4();
};

class cSC4App_00455AE0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual bool SaveCity_00455AE0(const cRZString &path, bool param2);   // +0x3c
	bool RequestSaveCity(bool showResult, bool param2);
	char pad_0x04[0x4c];
	cSC4City_00455AE0 *city;   // +0x50
};
#undef SLOT4
#undef SLOT
#pragma code_seg(".text$00455AE0")
bool cSC4App_00455AE0::RequestSaveCity(bool showResult, bool param2)
{
	bool saved = false;
	cSC4WaitCursor_00455AE0 cursor(0, 1, 1, 1);
	if (city)
	{
		if (city->vfn_0x1a4())
		{
			cSLString title_00455AE0(0x6a231eaa, 0xaa666afd, true);
			cSLString text(0x6a231eaa, 0xca666b15, true);
			ShowMessage_00455AE0(title_00455AE0, text);
			return false;
		}
		cRZString path;
		city->GetSavePath(path);
		if (!path.empty())
		{
			saved = SaveCity_00455AE0(path, param2);
			city->GetSavePath(path);
			cRZString fileName;
			GetFileNameFromPath_00455AE0(path, fileName, true);
			if (saved)
			{
				if (showResult)
				{
					cSLString title_00455AE0(0x6a231eaa, 0x2a56cda8, true);
					cSLString text(0x6a231eaa, 0x2a56ce36, true);
					text += " (" + fileName + ")";
					ShowMessage_00455AE0(title_00455AE0, text);
				}
			}
			else
			{
				cSLString title_00455AE0(0x6a231eaa, 0x2a56cda8, true);
				cSLString text(0x6a231eaa, 0x4a56ce71, true);
				text += " (" + fileName + ")";
				ShowMessage_00455AE0(title_00455AE0, text);
			}
		}
	}
	return saved;
}
#pragma code_seg()
