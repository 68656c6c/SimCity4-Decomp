//@@block 00449C70
// near misses for cSC4App (see w26_app1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cGZAppBase.h"
#include "cIGZWinMessageTarget.h"
#include "cISC4App.h"

class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; class SC4String; struct SC4VideoPreferences;
template <typename T> class cRZAutoRefCount;

// Field offsets in the cISC4App-override functions are relative to the cISC4App subobject
// (full object + 0xC); the compiler adjusts them: AT is written in that frame.
#define AT(T, off) (*(T *)((char *)this + 0xC + (off)))
#define OB(T, off) (*(T *)((char *)this + (off)))
#define mAppName AT(cRZString, 0x58)
#define mAppDir AT(cRZString, 0x6C)
#define mCDAppDir AT(cRZString, 0x80)
#define mPluginDir AT(cRZString, 0xBC)
#define mCDPluginDir AT(cRZString, 0xD0)
#define mSkuDir AT(cRZString, 0xF8)
#define mUserDataDir AT(cRZString, 0x10C)
#define mUserPluginDir AT(cRZString, 0x120)
#define mRegionsDir AT(cRZString, 0x134)
#define mMySimDir AT(cRZString, 0x148)
#define mAlbumDir AT(cRZString, 0x15C)
#define mHTTPCacheDir AT(cRZString, 0x170)
#define mTempDir AT(cRZString, 0x184)
#define mExceptionDir AT(cRZString, 0x198)
#define mTestScriptDir AT(cRZString, 0x1AC)

// cSC4App: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget (+8),
// cISC4App (+0xC, 0xA86AF0), cGZApp (+0x10).
class cSC4App : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget, public cISC4App, public cGZAppBase
{
public:
	char data[0x700];
	virtual bool GetAppName(cIGZString &szNameOut);
	virtual bool GetAppDirectory(cIGZString &szPathOut);
	virtual bool GetCDAppDirectory(cIGZString &szPathOut);
	virtual bool GetPluginDirectory(cIGZString &szPathOut);
	virtual bool GetCDPluginDirectory(cIGZString &szPathOut);
	virtual bool GetSkuSpecificDirectory(cIGZString &szPathOut);
	virtual bool GetUserDataDirectory(cIGZString &szPathOut);
	virtual bool GetUserPluginDirectory(cIGZString &szPathOut);
	virtual bool GetRegionsDirectory(cIGZString &szPathOut);
	virtual bool GetMySimDirectory(cIGZString &szPathOut);
	virtual bool GetAlbumDirectory(cIGZString &szPathOut);
	virtual bool GetHTTPCacheDirectory(cIGZString &szPathOut);
	virtual bool GetTempDirectory(cIGZString &szPathOut);
	virtual bool GetExceptionReportsDirectory(cIGZString &szPathOut);
	virtual bool GetTestScriptDirectory(cIGZString &szPathOut);
	virtual bool GetAppIniFileName(cIGZString &szPathOut);
	virtual bool GetAppPreferencesFileName(cIGZString &szPathOut);
	virtual bool GetDebugFunctionalityEnabled(void);
	virtual void SetDebugFunctionalityEnabled(bool b);
	virtual bool GetPopupDialogsEnabled(void);
	virtual void SetPopupDialogsEnabled(bool b);
	virtual SC4Preferences *GetPreferences(void);
	virtual SC4NewCitySpecification *GetNewCitySpecification(void);
	virtual void *GetDebugConsole(void);
	virtual cIGZGimexFactory *GetGimexFactory(void);
	virtual cISCStringDetokenizer *GetStringDetokenizer(void);
	virtual cISLWinLocationSaver *GetWinLocationSaver(void);
	virtual cRZString *GetExceptionReportsDirectory2(void) const;
	virtual cRZString *GetExceptionReportsDirectory3(void) const;
	virtual void *GetGlyphTextureManager(void);
	virtual void *GetTutorialRegistry(void);
	virtual bool IsRunFirstTimeAfterInstall(void);
	virtual cISC4RenderProperties *GetRenderProperties(void);
	virtual cISCLua *GetLuaInterpreter(void);
	virtual cISC4Region *GetRegion(void);
	virtual bool EnableFullGamePauseOnAppFocusLoss(bool bEnable);
	void PostCityMessage(cISC4City *city, uint32_t type, uint32_t d1, uint32_t d2, bool post);
	void PostSC4AppMessage(uint32_t type, bool post);
	virtual void RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual void RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual bool OnIdle(uint32_t unknown1);
	virtual bool ApplyVideoPreferences(const SC4VideoPreferences &sPreferences);
	virtual bool GetAutoVideoPreferences(SC4VideoPreferences &pPreferencesOut);
	virtual bool GetDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual bool GetCDDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual bool GetAppPreferencesFilePath(cIGZString &szPathOut);
	virtual bool RegisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool UnregisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown);
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool WindowSetup();
	virtual bool WindowShutdown();
	virtual void ReadPreferences();
	virtual bool ReadCommandLine();
	virtual void SetupWinCtrlMgr();
	virtual void P9();
	virtual void SetupFontSet();
	virtual void FullGamePause(bool b);
	virtual void GainLoseFocus(bool b);
};

#pragma code_seg(".text$00449340")
void cSC4App::GainLoseFocus(bool b)
{
	if (OB(bool, 0x5D0))
	{
		bool p = !b;
		if (OB(bool, 0x5D1) != p)
			FullGamePause(p);
	}
}

#pragma code_seg()












