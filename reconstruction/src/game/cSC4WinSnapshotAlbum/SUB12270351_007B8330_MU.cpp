// Snapshot album: the text that is stored with a picture of the city (a mark, player, city and mayor names,
// date, population, funds, rating and the view), one entry per line.
// codegen-only: no vtable store for the string interfaces, both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}   // (game code inlines it)
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

class cRZTime_007B8330
{
public:
	uint32_t Seconds_007B8330() const;
	uint32_t mTime;
};

class cRZDate_007B8330
{
public:
	cRZDate_007B8330();
	virtual ~cRZDate_007B8330();
protected:
	uint32_t dateCode;
};

class cIGZDate_007B8330 : public cIGZUnknown
{
public:
	virtual void Set(uint32_t day, uint32_t year) = 0;
	virtual void Set(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual void Set(const cRZTime_007B8330 &time) = 0;
	virtual void Set(uint32_t dateCode) = 0;
	virtual void Set(const char *monthAbbr, uint32_t day, uint32_t year) = 0;
	virtual void Copy(const cIGZDate_007B8330 &src) = 0;
	virtual void Clone_007B8330(cIGZDate_007B8330 **out) = 0;
	virtual bool Between_007B8330(const cIGZDate_007B8330 &lower, const cIGZDate_007B8330 &upper) const = 0;
	virtual int CompareTo(const cIGZDate_007B8330 &other) const = 0;
	virtual uint32_t WeekDay_007B8330() const = 0;
	virtual uint32_t Year() const = 0;
	virtual uint32_t DayOfYear_007B8330() const = 0;
	virtual uint32_t DayOfMonth() const = 0;
	virtual uint32_t FirstDayOfMonth_007B8330() const = 0;
	virtual uint32_t FirstDayOfMonth_007B8330(uint32_t month) const = 0;
	virtual uint32_t Hash() const = 0;
	virtual bool IsValid() const = 0;
	virtual int Leap_007B8330() const = 0;
	virtual void MaxDate_007B8330(const cIGZDate_007B8330 &other, cIGZDate_007B8330 &result) const = 0;
	virtual void MinDate_007B8330(const cIGZDate_007B8330 &other, cIGZDate_007B8330 &result) const = 0;
	virtual uint32_t Month() const = 0;
	virtual void Previous_007B8330(uint32_t dayOfWeek, cIGZDate_007B8330 &result) const = 0;
	virtual uint32_t YearLastTwoDigits_007B8330() const = 0;
	virtual uint32_t DayNumber() const = 0;
	virtual bool operator<(const cIGZDate_007B8330 &other) const = 0;
	virtual bool operator<=(const cIGZDate_007B8330 &other) const = 0;
	virtual bool operator>(const cIGZDate_007B8330 &other) const = 0;
	virtual bool operator>=(const cIGZDate_007B8330 &other) const = 0;
	virtual bool operator==(const cIGZDate_007B8330 &other) const = 0;
	virtual bool operator!=(const cIGZDate_007B8330 &other) const = 0;
	virtual int32_t operator-(const cIGZDate_007B8330 &other) const = 0;
	virtual int32_t operator+(const cIGZDate_007B8330 &other) const = 0;
	virtual int32_t operator-(int32_t days) const = 0;
	virtual int32_t operator+(int32_t days) const = 0;
	virtual cIGZDate_007B8330 &operator++() = 0;
	virtual cIGZDate_007B8330 &operator--() = 0;
	virtual cIGZDate_007B8330 &operator+=(int32_t days) = 0;
	virtual cIGZDate_007B8330 &operator-=(int32_t days) = 0;
	virtual void DateString_007B8330(cIGZString &out, uint32_t format) const = 0;
	virtual bool DayWithinMonth_007B8330(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual uint32_t DaysInYear_007B8330(uint32_t year) = 0;
	virtual uint32_t Jday_007B8330(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual int LeapYear_007B8330(uint32_t year) = 0;
};

class cGZDate_007B8330 : public cRZDate_007B8330, public cIGZDate_007B8330
{
public:
	cGZDate_007B8330();
	cGZDate_007B8330(const cIGZDate_007B8330 &d);
	cGZDate_007B8330(const cGZDate_007B8330 &d);
	cGZDate_007B8330(const cRZDate_007B8330 &d);
	cGZDate_007B8330(uint32_t month, uint32_t day, uint32_t year);
	cGZDate_007B8330(uint32_t dateCode);
	virtual ~cGZDate_007B8330();   // 0x009128BF

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void Set(uint32_t day, uint32_t year);
	virtual void Set(uint32_t month, uint32_t day, uint32_t year);
	virtual void Set(const cRZTime_007B8330 &time);
	virtual void Set(uint32_t dateCode);
	virtual void Set(const char *monthAbbr, uint32_t day, uint32_t year);
	virtual void Copy(const cIGZDate_007B8330 &src);
	virtual void Clone_007B8330(cIGZDate_007B8330 **out);
	virtual bool Between_007B8330(const cIGZDate_007B8330 &lower, const cIGZDate_007B8330 &upper) const;
	virtual int CompareTo(const cIGZDate_007B8330 &other) const;
	virtual uint32_t WeekDay_007B8330() const;
	virtual uint32_t Year() const;
	virtual uint32_t DayOfYear_007B8330() const;
	virtual uint32_t DayOfMonth() const;
	virtual uint32_t FirstDayOfMonth_007B8330() const;
	virtual uint32_t FirstDayOfMonth_007B8330(uint32_t month) const;
	virtual uint32_t Hash() const;
	virtual bool IsValid() const;
	virtual int Leap_007B8330() const;
	virtual void MaxDate_007B8330(const cIGZDate_007B8330 &other, cIGZDate_007B8330 &result) const;
	virtual void MinDate_007B8330(const cIGZDate_007B8330 &other, cIGZDate_007B8330 &result) const;
	virtual uint32_t Month() const;
	virtual void Previous_007B8330(uint32_t dayOfWeek, cIGZDate_007B8330 &result) const;
	virtual uint32_t YearLastTwoDigits_007B8330() const;
	virtual uint32_t DayNumber() const;
	virtual bool operator<(const cIGZDate_007B8330 &other) const;
	virtual bool operator<=(const cIGZDate_007B8330 &other) const;
	virtual bool operator>(const cIGZDate_007B8330 &other) const;
	virtual bool operator>=(const cIGZDate_007B8330 &other) const;
	virtual bool operator==(const cIGZDate_007B8330 &other) const;
	virtual bool operator!=(const cIGZDate_007B8330 &other) const;
	virtual int32_t operator-(const cIGZDate_007B8330 &other) const;
	virtual int32_t operator+(const cIGZDate_007B8330 &other) const;
	virtual int32_t operator-(int32_t days) const;
	virtual int32_t operator+(int32_t days) const;
	virtual cIGZDate_007B8330 &operator++();
	virtual cIGZDate_007B8330 &operator--();
	virtual cIGZDate_007B8330 &operator+=(int32_t days);
	virtual cIGZDate_007B8330 &operator-=(int32_t days);
	virtual void DateString_007B8330(cIGZString &out, uint32_t format) const;
	virtual bool DayWithinMonth_007B8330(uint32_t month, uint32_t day, uint32_t year);
	virtual uint32_t DaysInYear_007B8330(uint32_t year);
	virtual uint32_t Jday_007B8330(uint32_t month, uint32_t day, uint32_t year);
	virtual int LeapYear_007B8330(uint32_t year);

	virtual cGZDate_007B8330 operator++(int);
	virtual cGZDate_007B8330 operator--(int);

protected:
	uint32_t refCount;
};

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

class cIGZLanguageUtility_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void vfn_0x14_007B8330();
	virtual void vfn_0x18_007B8330();
	virtual void vfn_0x1c_007B8330();
	virtual void vfn_0x20_007B8330();
	virtual void vfn_0x24_007B8330();
	virtual bool MakeDateString(uint32_t month, uint32_t day, uint32_t year, cIGZString &text, uint32_t format);   // 0x28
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
	virtual cIGZLanguageUtility_007B8330 *GetLanguageUtility(uint32_t language);   // 0x98
};
cIGZLanguageManager_007B8330 *RZGetLanguageManager_007B8330();   // 0x00913D7A

class cISC4BudgetSimulator_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void vfn_0x14_007B8330();
	virtual __int64 GetTotalFunds();   // 0x18
};
class cISC4City_007B8330 : public cIGZUnknown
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
	virtual void GetCityName(cRZString &name);   // 0x30
	virtual void vfn_0x34_007B8330();
	virtual void vfn_0x38_007B8330();
	virtual void vfn_0x3c_007B8330();
	virtual void GetMayorName(cRZString &name);   // 0x40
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
	virtual void vfn_0x98_007B8330();
	virtual void vfn_0x9c_007B8330();
	virtual void vfn_0xa0_007B8330();
	virtual void vfn_0xa4_007B8330();
	virtual void vfn_0xa8_007B8330();
	virtual void vfn_0xac_007B8330();
	virtual void vfn_0xb0_007B8330();
	virtual void vfn_0xb4_007B8330();
	virtual void vfn_0xb8_007B8330();
	virtual void vfn_0xbc_007B8330();
	virtual void vfn_0xc0_007B8330();
	virtual void vfn_0xc4_007B8330();
	virtual void vfn_0xc8_007B8330();
	virtual void vfn_0xcc_007B8330();
	virtual cISC4BudgetSimulator_007B8330 *GetBudgetSimulator();   // 0xd0
};
class cISC4Simulator_007B8330 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B8330();
	virtual void vfn_0x10_007B8330();
	virtual void GetSimStartDate(cIGZDate_007B8330 &date);   // 0x14
	virtual void vfn_0x18_007B8330();
	virtual cIGZDate_007B8330 *GetSimDate();   // 0x1c
};
class cISC4ResidentialSimulator_007B8330 : public cIGZUnknown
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
	virtual int32_t GetPopulation();   // 0x40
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
class cISC4View3DWin_007B8330 : public cIGZUnknown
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
	virtual bool PickTerrain(int32_t x, int32_t y, float *position, bool flag);   // 0x90
};
struct cSC4ViewState_007B8330
{
	void GetZoomAndRotation(uint32_t *zoom, uint32_t *rotation);   // 0x007F66A0

	uint8_t pad_0x00[0x28];
	int32_t width;    // +0x28
	int32_t height;   // +0x2c
};
extern cISC4City_007B8330 *gCity_007B8330;                                 // 0x00B43CEC
extern cISC4Simulator_007B8330 *gSimulator_007B8330;                       // 0x00B43D5C
extern cISC4ResidentialSimulator_007B8330 *gResidentialSimulator_007B8330; // 0x00B43DA4
extern cISC4MayorRating_007B8330 *gMayorRating_007B8330;                   // 0x00B43CAC
extern cSC4ViewState_007B8330 *gViewState_007B8330;                        // 0x00B43DD8
extern cISC4View3DWin_007B8330 *gView3DWin_007B8330;                       // 0x00B43DC4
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
	cISC4City_007B8330 *city = gCity_007B8330;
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
			cIGZDate_007B8330 *today = simulator->GetSimDate();
			cIGZLanguageUtility_007B8330 *language = RZGetLanguageManager_007B8330()->GetLanguageUtility(0);
			dayNumber.Sprintf("%d", today->DayNumber());
			cGZDate_007B8330 start;
			simulator->GetSimStartDate(start);
			int32_t year = today->Year() - start.Year();
			while (year > 10000)
				year -= 10000;
			language->MakeDateString(today->Month(), today->DayOfMonth(), year, dateText, 0);
		}
		cISC4ResidentialSimulator_007B8330 *residential = gResidentialSimulator_007B8330;
		if (residential)
			population.Sprintf("%d", residential->GetPopulation());

		cISC4BudgetSimulator_007B8330 *budget = city->GetBudgetSimulator();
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
			cISC4View3DWin_007B8330 *window = gView3DWin_007B8330;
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
// submitted: noratheexplora; model Claude Opus 5.6
