#ifndef SC4_CSC4APP_H
#define SC4_CSC4APP_H
// cSC4App: the application object of the game. cISC4App stands at +0xC.
#include <list>
#include "cGZAppBase.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinMessageTarget.h"
#include "cISC4App.h"
#include "cRZCrashReporter.h"
#include "cRZString.h"
#include "cRZTimer.h"

class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; struct SC4VideoPreferences;
class cIPrefStore;
class cWinSC4App;
class cIGZMessage2;

struct ShutdownCallbackData { bool (*callback)(void *); void *data; };

class cSC4App : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget, public cISC4App, public cGZAppBase
{
public:
	virtual void GetAppName(cIGZString &szNameOut);
	virtual void GetAppDirectory(cIGZString &szPathOut);
	virtual void GetCDAppDirectory(cIGZString &szPathOut);
	virtual void GetPluginDirectory(cIGZString &szPathOut);
	virtual void GetCDPluginDirectory(cIGZString &szPathOut);
	virtual void GetSkuSpecificDirectory(cIGZString &szPathOut);
	virtual void GetUserDataDirectory(cIGZString &szPathOut);
	virtual void GetUserPluginDirectory(cIGZString &szPathOut);
	virtual void GetRegionsDirectory(cIGZString &szPathOut);
	virtual void GetMySimDirectory(cIGZString &szPathOut);
	virtual void GetAlbumDirectory(cIGZString &szPathOut);
	virtual void GetHTTPCacheDirectory(cIGZString &szPathOut);
	virtual void GetTempDirectory(cIGZString &szPathOut);
	virtual void GetExceptionReportsDirectory(cIGZString &szPathOut);
	virtual void GetTestScriptDirectory(cIGZString &szPathOut);
	virtual void GetAppIniFileName(cIGZString &szPathOut);
	virtual void GetAppIniFilePath(cIGZString &szPathOut);
	virtual void GetAppPreferencesFileName(cIGZString &szPathOut);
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
	virtual void EnableFullGamePauseOnAppFocusLoss(bool bEnable);
	void PostCityMessage(cISC4City *city, uint32_t type, uint32_t d1, uint32_t d2, bool post);
	void PostSC4AppMessage(uint32_t type, bool post);
	virtual void RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual void RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime);
	virtual bool OnIdle(uint32_t unknown1);
	virtual void ApplyVideoPreferences(const SC4VideoPreferences &sPreferences);
	virtual void GetAutoVideoPreferences(SC4VideoPreferences &pPreferencesOut);
	virtual void GetDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual void GetCDDataDirectory(cIGZString &szPathOut, int32_t index);
	virtual void GetAppPreferencesFilePath(cIGZString &szPathOut);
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

	// The names of the members are ours, after the functions that return them.
	char unknown_0x40[0xC];
	cIGZWin *mMainWindow;                        // +0x4C
	cWinSC4App *mAppWindow;                      // +0x50
	cISC4Nation *mNation;                        // +0x54
	char unknown_0x58[0x4];
	cISC4City *mCity;                            // +0x5C
	char unknown_0x60[0x4];
	cRZString mAppName;                          // +0x64
	cRZString mAppDir;                           // +0x78
	cRZString mCDAppDir;                         // +0x8C
	cRZString mDataDir;                          // +0xA0
	cRZString mCDDataDir;                        // +0xB4
	cRZString mPluginDir;                        // +0xC8
	cRZString mCDPluginDir;                      // +0xDC
	char unknown_0xF0[0x14];
	cRZString mSkuDir;                           // +0x104
	cRZString mUserDataDir;                      // +0x118
	cRZString mUserPluginDir;                    // +0x12C
	cRZString mRegionsDir;                       // +0x140
	cRZString mMySimDir;                         // +0x154
	cRZString mAlbumDir;                         // +0x168
	cRZString mHTTPCacheDir;                     // +0x17C
	cRZString mTempDir;                          // +0x190
	cRZString mExceptionDir;                     // +0x1A4
	cRZString mTestScriptDir;                    // +0x1B8
	char mTutorialRegistry[4];                   // +0x1CC
	char unknown_0x1D0[0x18];
	cRZCrashReporter mCrashReporter;             // +0x1E8
	char unknown_0x314[0xC];
	cRZTimer mTimer_0x320;                       // +0x320
	uint32_t mTime_0x338;                        // +0x338
	char unknown_0x33C[0x4];
	cRZTimer mTimer_0x340;                       // +0x340
	uint32_t mTime_0x358;                        // +0x358
	char unknown_0x35C[0x4];
	cRZTimer mTimer_0x360;                       // +0x360
	cRZTimer mTimer_0x378;                       // +0x378
	cRZTimer mTimer_0x390;                       // +0x390
	uint32_t mTime_0x3A8;                        // +0x3A8
	uint32_t mTime_0x3AC;                        // +0x3AC
	SC4Preferences *mPreferences;                // +0x3B0
	char mNewCitySpecification[0x208];           // +0x3B4
	void *mDebugConsole;                         // +0x5BC
	cIGZGimexFactory *mGimexFactory;             // +0x5C0
	cISCStringDetokenizer *mStringDetokenizer;   // +0x5C4
	cISLWinLocationSaver *mWinLocationSaver;     // +0x5C8
	std::list<ShutdownCallbackData> mShutdownCallbacks; // +0x5CC
	bool mFullPauseEnabled;                      // +0x5D0
	bool mFlag5D1;                               // +0x5D1
	char unknown_0x5D2[0x5E];
	cISC4RenderProperties *mRenderProperties;    // +0x630
	cIPrefStore *mPropertySystem;                // +0x634
	char unknown_0x638[0x18];
	bool mDebugFunctionalityEnabled;             // +0x650
	bool mPopupDialogsEnabled;                   // +0x651
	char unknown_0x652[0xE];
	void *mGlyphTextureManager;                  // +0x660
	cISCLua *mLuaInterpreter;                    // +0x664
	bool mRunFirstTimeAfterInstall;              // +0x668
	char unknown_0x669[0x7];
};

#endif
