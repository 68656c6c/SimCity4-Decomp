// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>

#include <stdio.h>
#include <stdlib.h>
#include "cIGZCmdLine.h"
#include "cIGZFramework.h"
#include "cSC4App.h"
#include "SC4Preferences.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

class cISC4RenderProperties : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0044EED0(); virtual void vfn_0x10_0044EED0(); virtual void vfn_0x14_0044EED0(); virtual void vfn_0x18_0044EED0();
	virtual void vfn_0x1C_0044EED0(); virtual void vfn_0x20_0044EED0();
	virtual void SetOption(int option, bool enabled);   // +0x24, 0x007DDE60 of the table 0x00ABB6C0
};

uint32_t RZHexToULong_0044EED0(const char *text);             // 0x0090FCEF
float RZStringToFloat_0044EED0(const char *text);             // 0x00910991
bool RZIsFullPathString_0044EED0(const cRZString *path);     // 0x009186E7
void SC4SetProcessorCount_0044EED0(int count);                // 0x005F8CD0
extern "C" __declspec(dllimport) void *__stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall SetPriorityClass_0044EED0(void *process, unsigned long priorityClass);

#pragma code_seg(".text$0044EED0")
void cSC4App::ReadCommandLine()
{
	cIGZCmdLine *commandLine = RZGetFramework()->CommandLine();
	cRZString option;
	cRZString alternateOption;
	cRZString value;

	if (commandLine->IsSwitchPresent(cRZString("ExceptionHandling"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mCrashReporter.SetHooked(false);
		if (value == "on" || value == "enabled")
			mCrashReporter.SetHooked(true);
		if (value == "verbose")
		{
			mCrashReporter.SetHooked(true);
			mCrashReporter.SetOption(6, true);
		}
	}
	if (commandLine->IsSwitchPresent(cRZString("IME"), value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mPreferences->imeEnabled = false;
		if (value == "on" || value == "enabled")
			mPreferences->imeEnabled = true;
	}
	if (commandLine->IsSwitchPresent('r', value, true))
	{
		uint32_t width = mPreferences->video.width;
		uint32_t height = mPreferences->video.height;
		uint32_t depth = mPreferences->video.depth;
		sscanf(value.c_str(), "%ux%ux%u", &width, &height, &depth);
		if (width == 0 || height == 0)
		{
			width = mPreferences->video.width;
			height = mPreferences->video.height;
		}
		FixStartupResolutionValuesIfNeeded(width, height);
		if (depth == 0)
			depth = mPreferences->video.depth;
		mPreferences->video.width = width;
		mPreferences->video.height = height;
		mPreferences->video.depth = depth;
	}
	if (commandLine->GetIndexOfSwitch(cRZString("f"), 0) >= 0)
		mPreferences->video.fullScreen = true;
	if (commandLine->GetIndexOfSwitch(cRZString("w"), 0) >= 0)
		mPreferences->video.fullScreen = false;
	if (commandLine->IsSwitchPresent(cRZString("g"), value, true))
	{
		if (value.size() != 0 && (value[0] == 'p' || value[0] == 'P'))
			mPreferences->pauseOnFocusLoss = true;
	}

	mDriverID = 0;
	if (commandLine->IsSwitchPresent(cRZString("d"), value, true))
	{
		value.MakeLower();
		if (value.find("opengl") < value.size())
			mDriverID = 0xc4554841;
		else if (value.find("soft") < value.size())
			mDriverID = 0x7aca35c6;
		else if (value.find("dx") < value.size())
			mDriverID = 0xbadb6906;
		else if (value.find("directx") < value.size())
			mDriverID = 0xbadb6906;
		else
			mDriverID = RZHexToULong_0044EED0(value.c_str());
	}
	if (commandLine->IsSwitchPresent(cRZString("l"), value, true))
	{
		if (value.size() != 0 && value[0] == ':')
		{
			value.erase(0, 1);
			if (value.size() != 0 && value[0] == '"')
				value.erase(0, 1);
			if (value.size() != 0 && value[value.size() - 1] == '"')
				value.resize(value.size() - 1);
		}
		if (value.size() >= 0x40)
			value.resize(0x3f);
		strcpy(mPreferences->languageName, value.c_str());
	}

	option = "audio";
	alternateOption = "sound";
	if (commandLine->IsSwitchPresent(option, value, true) || commandLine->IsSwitchPresent(alternateOption, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
		{
			mPreferences->audio.soundEnabled = false;
			mPreferences->audio.field_0x65 = false;
		}
		else if (value == "on" || value == "enabled")
		{
			mPreferences->audio.soundEnabled = true;
			mPreferences->audio.field_0x65 = true;
		}
	}
	option = "radio";
	alternateOption = "music";
	if (commandLine->IsSwitchPresent(option, value, true) || commandLine->IsSwitchPresent(alternateOption, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mPreferences->audio.musicEnabled = 0;
		else if (value == "on" || value == "enabled")
			mPreferences->audio.musicEnabled = 1;
	}
	option = "sim";
	if (commandLine->IsSwitchPresent(option, value, true))
		mPreferences->simulatorSpeed = RZStringToFloat_0044EED0(value.c_str());
	option = "RDD";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		if (value == "off" || value == "disabled")
			mPreferences->rddEnabled = false;
		else if (value == "on" || value == "enabled")
			mPreferences->rddEnabled = true;
	}
	option = "UserDir";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		cRZString lowerValue_0044EED0(value);
		lowerValue_0044EED0.MakeLower();
		if (lowerValue_0044EED0 == "off" || lowerValue_0044EED0 == "disabled")
			mUserDataDir = mDataDir;
		else if (RZIsFullPathString_0044EED0(&value))
			mUserDataDir = value;
	}
	option = "CPUCount";
	if (commandLine->IsSwitchPresent(option, value, true))
		SC4SetProcessorCount_0044EED0(atoi(value.c_str()));
	option = "CPUPriority";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		if (value == "low")
			SetPriorityClass_0044EED0(GetCurrentProcess(), 0x40);
	}
	option = "AutoZoomChange";
	if (commandLine->IsSwitchPresent(option, value, true))
	{
		value.MakeLower();
		cRZAutoRefCount<cISC4RenderProperties> &renderProperties = mRenderProperties;
		if (value == "off" || value == "disabled")
			renderProperties->SetOption(0x25, false);
		else if (value == "on" || value == "enabled")
			renderProperties->SetOption(0x25, true);
	}
}
#pragma code_seg()
