// Snapshot album: adds a picture of the city with its texts to the album of the current city.
// codegen-only: no vtable store for the string interfaces, both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cISC4City.h"
#include "cISC4BudgetSimulator.h"
#include "cGZDate.h"
#include "cIGZLanguageUtility.h"
#include "cISC4ResidentialSimulator.h"
#include "cISC4View3DWin.h"

class cFileVersionInfo_007BD9A0
{
public:
	cFileVersionInfo_007BD9A0();            // 0x008915C1
	virtual ~cFileVersionInfo_007BD9A0();   // 0x008915EC
	bool GetUserNameString(cRZString *name, const cRZString *defaultName);   // 0x008919B1, does not use this

	cRZString path;
	uint32_t field_0x18;
	char *buffer;
	uint16_t *info;
};

class cIGZLanguageManager_007BD9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007BD9A0();
	virtual void vfn_0x10_007BD9A0();
	virtual void vfn_0x14_007BD9A0();
	virtual void vfn_0x18_007BD9A0();
	virtual void vfn_0x1c_007BD9A0();
	virtual void vfn_0x20_007BD9A0();
	virtual void vfn_0x24_007BD9A0();
	virtual void vfn_0x28_007BD9A0();
	virtual void vfn_0x2c_007BD9A0();
	virtual void vfn_0x30_007BD9A0();
	virtual void vfn_0x34_007BD9A0();
	virtual void vfn_0x38_007BD9A0();
	virtual void vfn_0x3c_007BD9A0();
	virtual void vfn_0x40_007BD9A0();
	virtual void vfn_0x44_007BD9A0();
	virtual void vfn_0x48_007BD9A0();
	virtual void vfn_0x4c_007BD9A0();
	virtual void vfn_0x50_007BD9A0();
	virtual void vfn_0x54_007BD9A0();
	virtual void vfn_0x58_007BD9A0();
	virtual void vfn_0x5c_007BD9A0();
	virtual void vfn_0x60_007BD9A0();
	virtual void vfn_0x64_007BD9A0();
	virtual void vfn_0x68_007BD9A0();
	virtual void vfn_0x6c_007BD9A0();
	virtual void vfn_0x70_007BD9A0();
	virtual void vfn_0x74_007BD9A0();
	virtual void vfn_0x78_007BD9A0();
	virtual void vfn_0x7c_007BD9A0();
	virtual void vfn_0x80_007BD9A0();
	virtual void vfn_0x84_007BD9A0();
	virtual void vfn_0x88_007BD9A0();
	virtual void vfn_0x8c_007BD9A0();
	virtual void vfn_0x90_007BD9A0();
	virtual void vfn_0x94_007BD9A0();
	virtual cIGZLanguageUtility *GetLanguageUtility(uint32_t language);   // 0x98
};
cIGZLanguageManager_007BD9A0 *RZGetLanguageManager_007BD9A0();   // 0x00913D7A

class cISC4Simulator_007BD9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007BD9A0();
	virtual void vfn_0x10_007BD9A0();
	virtual void GetSimStartDate(cIGZDate &date);   // 0x14
	virtual void vfn_0x18_007BD9A0();
	virtual cIGZDate *GetSimDate();   // 0x1c
};
class cISC4MayorRating_007BD9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007BD9A0();
	virtual void vfn_0x10_007BD9A0();
	virtual void vfn_0x14_007BD9A0();
	virtual void vfn_0x18_007BD9A0();
	virtual void vfn_0x1c_007BD9A0();
	virtual void vfn_0x20_007BD9A0();
	virtual void vfn_0x24_007BD9A0();
	virtual void vfn_0x28_007BD9A0();
	virtual void vfn_0x2c_007BD9A0();
	virtual void vfn_0x30_007BD9A0();
	virtual int32_t GetRating(uint32_t kind, int32_t *value);   // 0x34
};
struct cSC4ViewState_007BD9A0
{
	void GetZoomAndRotation(uint32_t *zoom, uint32_t *rotation);   // 0x007F66A0

	uint8_t pad_0x00[0x28];
	int32_t width;    // +0x28
	int32_t height;   // +0x2c
};
extern cISC4City *gCity_007BD9A0;                                 // 0x00B43CEC
extern cISC4Simulator_007BD9A0 *gSimulator_007BD9A0;                       // 0x00B43D5C
extern cISC4ResidentialSimulator *gResidentialSimulator_007BD9A0; // 0x00B43DA4
extern cISC4MayorRating_007BD9A0 *gMayorRating_007BD9A0;                   // 0x00B43CAC
extern cSC4ViewState_007BD9A0 *gViewState_007BD9A0;                        // 0x00B43DD8
extern cISC4View3DWin *gView3DWin_007BD9A0;                       // 0x00B43DC4
extern const char *DAT_00b0dbf8_007BD9A0;                         // "SanityCheck"

class cISC4Region_007BD9A0 : public cIGZUnknown
{
public:
	virtual const cIGZString &GetName();   // 0x0c
};
class cISC4Nation_007BD9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007BD9A0();
	virtual void vfn_0x10_007BD9A0();
	virtual void vfn_0x14_007BD9A0();
	virtual void vfn_0x18_007BD9A0();
	virtual void vfn_0x1c_007BD9A0();
	virtual cISC4Region_007BD9A0 *GetActiveRegion();   // 0x20
};
class cISC4App_007BD9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007BD9A0();
	virtual void vfn_0x10_007BD9A0();
	virtual void vfn_0x14_007BD9A0();
	virtual void vfn_0x18_007BD9A0();
	virtual void vfn_0x1c_007BD9A0();
	virtual void vfn_0x20_007BD9A0();
	virtual void vfn_0x24_007BD9A0();
	virtual void vfn_0x28_007BD9A0();
	virtual void vfn_0x2c_007BD9A0();
	virtual void vfn_0x30_007BD9A0();
	virtual void vfn_0x34_007BD9A0();
	virtual void vfn_0x38_007BD9A0();
	virtual void vfn_0x3c_007BD9A0();
	virtual void vfn_0x40_007BD9A0();
	virtual void vfn_0x44_007BD9A0();
	virtual void vfn_0x48_007BD9A0();
	virtual void vfn_0x4c_007BD9A0();
	virtual void vfn_0x50_007BD9A0();
	virtual void vfn_0x54_007BD9A0();
	virtual void vfn_0x58_007BD9A0();
	virtual void vfn_0x5c_007BD9A0();
	virtual void vfn_0x60_007BD9A0();
	virtual void vfn_0x64_007BD9A0();
	virtual void vfn_0x68_007BD9A0();
	virtual void vfn_0x6c_007BD9A0();
	virtual void vfn_0x70_007BD9A0();
	virtual void vfn_0x74_007BD9A0();
	virtual void vfn_0x78_007BD9A0();
	virtual void vfn_0x7c_007BD9A0();
	virtual void vfn_0x80_007BD9A0();
	virtual void vfn_0x84_007BD9A0();
	virtual cISC4Nation_007BD9A0 *GetNation();   // 0x88
};
extern cISC4App_007BD9A0 *gApp_007BD9A0;   // 0x00B43C94

class cRZFile
{
public:
	cRZFile(const cRZString &path);   // 0x918C00
	~cRZFile();                       // 0x918C70
	bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);   // 0x919B00
	bool SetLength(uint32_t length);              // 0x9188F1
	int32_t SeekToPosition(int32_t position);     // 0x918374
	bool Write(const void *data, uint32_t size);  // 0x9183AD
	bool Close();                                 // 0x9188A5
private:
	char pad_0x00[0x80];
};
bool RZFileRemove_007BD9A0(const cIGZString &path);                                        // 0x91A1A6
bool RZFileCopy_007BD9A0(const cIGZString &source, const cIGZString &dest, bool overwrite);   // 0x91A2F9
bool RZPathDirectory_007BD9A0(const cIGZString &path, cIGZString &directory);              // 0x91A847
bool RZPathStem_007BD9A0(const cIGZString &path, cIGZString &stem, bool withExtension);    // 0x91A93D
void SC4SanitizeFileName_007BD9A0(const cIGZString &name, cIGZString &result);             // 0x5F9BF0
void SC4LimitStringLength_007BD9A0(const cIGZString &source, cIGZString &result, uint32_t length);   // 0x5F8970
extern const char *DAT_00b0dbf0_007BD9A0;   // format of the album directory name

class cSC4WinSnapshotAlbum_007BD9A0
{
public:
	// 0x7B8330, visible for the same reason (its own copy is submissions/match/007B8330.cpp)
	static bool MakeSnapshotDescription(cRZString &text)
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
		cISC4City *city = gCity_007BD9A0;
		if (city)
		{
			mark = DAT_00b0dbf8_007BD9A0;
			cFileVersionInfo_007BD9A0 version;
			version.GetUserNameString(&userName, 0);
			city->GetCityName(cityName);
			city->GetMayorName(mayorName);

			cISC4Simulator_007BD9A0 *simulator = gSimulator_007BD9A0;
			if (simulator)
			{
				cIGZDate *today = simulator->GetSimDate();
				cIGZLanguageUtility *language = RZGetLanguageManager_007BD9A0()->GetLanguageUtility(0);
				dayNumber.Sprintf("%d", today->DayNumber());
				cGZDate start;
				simulator->GetSimStartDate(start);
				int32_t year = today->Year() - start.Year();
				while (year > 10000)
					year -= 10000;
				language->MakeDateString(today->Month(), today->DayOfMonth(), year, dateText, 0);
			}
			cISC4ResidentialSimulator *residential = gResidentialSimulator_007BD9A0;
			if (residential)
				population.Sprintf("%d", residential->GetPopulation());

			cISC4BudgetSimulator *budget = city->GetBudgetSimulator();
			if (budget)
				funds.Sprintf("%I64d", budget->GetTotalFunds());

			cISC4MayorRating_007BD9A0 *mayorRating = gMayorRating_007BD9A0;
			if (mayorRating)
			{
				int32_t value = 0;
				value = mayorRating->GetRating(0, &value);
				rating.Sprintf("%d", value);
			}

			cSC4ViewState_007BD9A0 *view = gViewState_007BD9A0;
			if (view)
			{
				int32_t cellX = 0;
				int32_t cellZ = 0;
				uint32_t zoom, rotation;
				view->GetZoomAndRotation(&zoom, &rotation);
				cISC4View3DWin *window = gView3DWin_007BD9A0;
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

	// codegen-only: the bodies of AddGraphic and of the three members it hands the two texts to are visible here.
	// The original does not treat the title and description strings of AddSnapshot_007BD9A0 as escaped (no zero stores and no
	// vtable store of the destructor); with any one of the four only declared it does (tested one by one, rel 0.074 to 0.176). Their own copies are 0x7BD3D0, 0x7BA030, 0x7BA300 and
	// 0x7B7F20; not byte-verified in this file.
	bool AddGraphic(const cRZString &source, const cRZString &title, const cRZString &description, const cIGZString &cityName, uint32_t cityID, bool deleteSource)
	{
		cRZString city;
		SC4SanitizeFileName_007BD9A0(cityName, city);
		SC4LimitStringLength_007BD9A0(city, city, 0x30);
		if (AlbumExists_007BD9A0(city, cityID) || CreateAlbum_007BD9A0(city, cityID))
		{
			bool result = false;
			cRZString sourceDirectory;
			cRZString currentDirectory;
			cRZString albumName;
			cRZString albumDirectory;
			cRZString path;
			cRZString fileName;
			RZPathDirectory_007BD9A0(source, sourceDirectory);
			currentDirectory = mAlbumRoot + mCurrentAlbum;
			albumName.Sprintf(DAT_00b0dbf0_007BD9A0, city.c_str(), cityID);
			albumName += '\\';
			albumDirectory = mAlbumRoot + albumName;
			if (sourceDirectory == albumDirectory)
			{
				RZPathStem_007BD9A0(source, fileName, true);
				path = source;
				result = true;
			}
			else if (MakeUniqueFileName_007BD9A0(albumDirectory, fileName))
			{
				path = albumDirectory;
				path += fileName;
				if (RZFileCopy_007BD9A0(source, path, true))
				{
					if (deleteSource)
						RZFileRemove_007BD9A0(source);
					result = true;
				}
			}
			if (result)
			{
				if (title.empty())
					SaveInformation_007BD9A0(path, fileName);
				else
					SaveInformation_007BD9A0(path, title);
				if (!description.empty())
					SaveDescription_007BD9A0(path, description);
				GoToAlbum_007BD9A0(city, cityID, true);
				RefreshGraphicList_007BD9A0(0);
				GoToGraphic_007BD9A0(fileName);
			}
			return result;
		}
		if (deleteSource)
			RZFileRemove_007BD9A0(source);
		return false;
	}

private:
	static bool ObfuscateData_007BD9A0(const cRZString &source, cRZString &result)   // 0x7B7F20
	{
		std::string data(source);
		for (uint32_t i = 0; i < data.size(); i++)
			data[i] ^= 0x7b;
		static_cast<std::string &>(result) = data;
		return true;
	}
	bool SaveInformation_007BD9A0(const cRZString &path, const cRZString &information)   // 0x7BA030
	{
		cRZString informationPath;
		cRZString data;
		GetInformationPath_007BD9A0(path, informationPath);
		ObfuscateData_007BD9A0(information, data);
		cRZFile file(informationPath);
		if (file.Open(2, 3, 1))
		{
			file.SetLength(0);
			file.SeekToPosition(0);
			file.Write(data.begin(), data.size());
			file.Close();
			return true;
		}
		return false;
	}
	bool SaveDescription_007BD9A0(const cRZString &path, const cRZString &description)   // 0x7BA300
	{
		cRZString descriptionPath;
		GetDescriptionPath_007BD9A0(path, descriptionPath);
		if (description.size())
		{
			cRZFile file(descriptionPath);
			if (file.Open(2, 3, 1))
			{
				file.SetLength(0);
				file.SeekToPosition(0);
				file.Write(description.begin(), description.size());
				file.Close();
			}
			else
				return false;
		}
		else
			RZFileRemove_007BD9A0(descriptionPath);
		return true;
	}
	bool AlbumExists_007BD9A0(cRZString &city, uint32_t cityID);                         // 0x7B7990
	bool CreateAlbum_007BD9A0(cRZString &city, uint32_t cityID);                         // 0x7BB320
	bool MakeUniqueFileName_007BD9A0(cRZString &directory, cRZString &name);             // 0x7B7F90
	void GetInformationPath_007BD9A0(const cRZString &path, cRZString &informationPath);   // 0x7B9140
	void GetDescriptionPath_007BD9A0(const cRZString &path, cRZString &descriptionPath);   // 0x7B9280
	bool GoToAlbum_007BD9A0(const cRZString &name, uint32_t cityID, bool create);        // 0x7BD200
	bool RefreshGraphicList_007BD9A0(bool *changed);                                     // 0x7BBD70
	bool GoToGraphic_007BD9A0(const cRZString &name);                                    // 0x7BA780

	char pad_0x00[0x40];
	cRZString mAlbumRoot;             // 0x40
	std::vector<cRZString> mAlbums;   // 0x54
	cRZString mCurrentAlbum;          // 0x60
};

#pragma code_seg(".text$007BD9A0")
bool __stdcall AddSnapshot_007BD9A0(cSC4WinSnapshotAlbum_007BD9A0 *album, const cRZString &source, bool deleteSource)
{
	cRZString description;
	cRZString title;
	cRZString cityName;
	cSC4WinSnapshotAlbum_007BD9A0::MakeSnapshotDescription(title);
	cISC4City *city = gCity_007BD9A0;
	uint32_t cityID;
	if (city)
	{
		city->GetCityName(cityName);
		cityID = city->GetCitySerialNumber();
	}
	else
	{
		static_cast<cIGZString &>(cityName) = gApp_007BD9A0->GetNation()->GetActiveRegion()->GetName();
		cityID = 0x10000000;
	}
	return album->AddGraphic(source, title, description, cityName, cityID, deleteSource);
}
#pragma code_seg()
