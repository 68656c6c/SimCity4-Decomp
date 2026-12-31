// Snapshot album: the text that is stored with a picture of the city (a mark, player, city and mayor names,
// date, population, funds, rating and the view), one entry per line.
// codegen-only: no vtable store for the string interfaces, both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZDate.h"
#include "cIGZLanguageUtility.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4View3DWin.h"
#include "cISC4ResidentialSimulator.h"
#include "cISC4City.h"
#include "cRZTime.h"
#include "cGZDate.h"

class cFileVersionInfo_007B8330
{
public:
	cFileVersionInfo_007B8330();            // 0x008915C1
	virtual ~cFileVersionInfo_007B8330();   // 0x008915EC
	bool GetUserNameString(cRZString *name, const cRZString *defaultName);   // 0x008919B1, does not use this

	cRZString path;
	uint32_t field_0x18;
	char *buffer;
	uint16_t *info;
};

class cIGZLanguageManager_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void vfn_0x14_007B8330();
	virtual void vfn_0x18_007B8330();
	virtual void vfn_0x1c_007B8330();
	virtual void vfn_0x20_007B8330();
	virtual void vfn_0x24_007B8330();
	virtual void vfn_0x28_007B8330();
	virtual void vfn_0x2c_007B8330();
	virtual void vfn_0x30_007B8330();
	virtual void vfn_0x34_007B8330();
	virtual void vfn_0x38_007B8330();
	virtual void vfn_0x3c_007B8330();
	virtual void vfn_0x40_007B8330();
	virtual void vfn_0x44_007B8330();
	virtual void vfn_0x48_007B8330();
	virtual void vfn_0x4c_007B8330();
	virtual void vfn_0x50_007B8330();
	virtual void vfn_0x54_007B8330();
	virtual void vfn_0x58_007B8330();
	virtual void vfn_0x5c_007B8330();
	virtual void vfn_0x60_007B8330();
	virtual void vfn_0x64_007B8330();
	virtual void vfn_0x68_007B8330();
	virtual void vfn_0x6c_007B8330();
	virtual void vfn_0x70_007B8330();
	virtual void vfn_0x74_007B8330();
	virtual void vfn_0x78_007B8330();
	virtual void vfn_0x7c_007B8330();
	virtual void vfn_0x80_007B8330();
	virtual void vfn_0x84_007B8330();
	virtual void vfn_0x88_007B8330();
	virtual void vfn_0x8c_007B8330();
	virtual void vfn_0x90_007B8330();
	virtual void vfn_0x94_007B8330();
	virtual cIGZLanguageUtility *GetLanguageUtility(uint32_t language);   // 0x98
};
cIGZLanguageManager_007B8330 *RZGetLanguageManager_007B8330();   // 0x00913D7A

class cISC4Simulator_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void GetSimStartDate(cIGZDate &date);   // 0x14
	virtual void vfn_0x18_007B8330();
	virtual cIGZDate *GetSimDate();   // 0x1c
};
class cISC4MayorRating_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void vfn_0x14_007B8330();
	virtual void vfn_0x18_007B8330();
	virtual void vfn_0x1c_007B8330();
	virtual void vfn_0x20_007B8330();
	virtual void vfn_0x24_007B8330();
	virtual void vfn_0x28_007B8330();
	virtual void vfn_0x2c_007B8330();
	virtual void vfn_0x30_007B8330();
	virtual int32_t GetRating(uint32_t kind, int32_t *value);   // 0x34
};
struct cSC4ViewState_007B8330
{
	void GetZoomAndRotation(uint32_t *zoom, uint32_t *rotation);   // 0x007F66A0

	uint8_t pad_0x00[0x28];
	int32_t width;    // +0x28
	int32_t height;   // +0x2c
};
extern cISC4City *gCity_007B8330;                                 // 0x00B43CEC
extern cISC4Simulator_007B8330 *gSimulator_007B8330;                       // 0x00B43D5C
extern cISC4ResidentialSimulator *gResidentialSimulator_007B8330; // 0x00B43DA4
extern cISC4MayorRating_007B8330 *gMayorRating_007B8330;                   // 0x00B43CAC
extern cSC4ViewState_007B8330 *gViewState_007B8330;                        // 0x00B43DD8
extern cISC4View3DWin *gView3DWin_007B8330;                       // 0x00B43DC4
extern const char *DAT_00b0dbf8_007B8330;                         // "SanityCheck"

#pragma code_seg(".text$007B8330")
bool MakeSnapshotDescription_007B8330(cRZString &text)
{
	cRZString mark;
	cRZString userName;
	cRZString cityName;
	cRZString mayorName;
	cRZString dayNumber;
	cRZString dateText;
	cRZString population;
	cRZString funds;
	cRZString rating;
	cRZString viewText;
	cRZString unused;   // (built and freed, not used)

	text.clear();
	cISC4City *city = gCity_007B8330;
	if (city)
	{
		mark = DAT_00b0dbf8_007B8330;
		cFileVersionInfo_007B8330 version;
		version.GetUserNameString(&userName, 0);
		city->GetCityName(cityName);
		city->GetMayorName(mayorName);

		cISC4Simulator_007B8330 *simulator = gSimulator_007B8330;
		if (simulator)
		{
			cIGZDate *today = simulator->GetSimDate();
			cIGZLanguageUtility *language = RZGetLanguageManager_007B8330()->GetLanguageUtility(0);
			dayNumber.Sprintf("%d", today->DayNumber());
			cGZDate start;
			simulator->GetSimStartDate(start);
			int32_t year = today->Year() - start.Year();
			while (year > 10000)
				year -= 10000;
			language->MakeDateString(today->Month(), today->DayOfMonth(), year, dateText, 0);
		}
		cISC4ResidentialSimulator *residential = gResidentialSimulator_007B8330;
		if (residential)
			population.Sprintf("%d", residential->GetPopulation());

		cISC4BudgetSimulator *budget = city->GetBudgetSimulator();
		if (budget)
			funds.Sprintf("%I64d", budget->GetTotalFunds());

		cISC4MayorRating_007B8330 *mayorRating = gMayorRating_007B8330;
		if (mayorRating)
		{
			int32_t value = 0;
			value = mayorRating->GetRating(0, &value);
			rating.Sprintf("%d", value);
		}

		cSC4ViewState_007B8330 *view = gViewState_007B8330;
		if (view)
		{
			int32_t cellX = 0;
			int32_t cellZ = 0;
			uint32_t zoom, rotation;
			view->GetZoomAndRotation(&zoom, &rotation);
			cISC4View3DWin *window = gView3DWin_007B8330;
			if (window)
			{
				float position[3];
				window->PickTerrain(view->width / 2, view->height / 2, position, false);
				cellX = (int32_t)(position[0] * 0.0625f);
				cellZ = (int32_t)(position[2] * 0.0625f);
			}
			viewText.Sprintf("%u,%u,%u,%u", zoom, rotation, cellX, cellZ);
		}

		text += mark;
		text += '\n';
		text += userName;
		text += '\n';
		text += cityName;
		text += '\n';
		text += mayorName;
		text += '\n';
		text += dayNumber;
		text += '\n';
		text += dateText;
		text += '\n';
		text += population;
		text += '\n';
		text += funds;
		text += '\n';
		text += rating;
		text += '\n';
		text += viewText;
		text += '\n';
		return true;
	}
	return false;
}
#pragma code_seg()
