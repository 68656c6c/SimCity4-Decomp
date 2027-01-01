#ifndef SC4_CSC4APP_H
#define SC4_CSC4APP_H
// cSC4App: the application object of the game, 0x670 bytes (0x0044C170 makes it). cISC4App stands at +0xC, cGZApp at +0x10.
// Virtual functions: the class tables 0x00A86C2C (+0), 0x00A86C1C (+4), 0x00A86C0C (+8), 0x00A86AF0 (+0xC), 0x00A86ABC (+0x10), 0x00A86AA4 (+0x14)
// and 0x00A86A68 (+0x2C), which the constructor 0x0044ACD0 stores. Names of functions: the Mac build.
#include <list>
#include <stddef.h>
#include "cGZApp.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinMessageTarget.h"
#include "cISC4App.h"
#include "cRZAutoRefCount.h"
#include "cRZCrashReporter.h"
#include "cRZString.h"
#include "cRZTimer.h"

class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; struct SC4VideoPreferences;
class cIGZIStream; class cIGZOStream; class cIGZPersistDBSegment; class cISC4AnimationCoordinator; class cSC4ToolTipManager;
class cIPrefStore; class cISC4AudioDirector;
class cGZMiscCommandSystemSupport; class cGZToolCommandSystemSupport; class cGZWinCommandSystemSupport; class cRZNetCommandGenerator;
class cWinSC4App;
class cIGZMessage2;

// A named mutex, 8 bytes, constructor 0x00920AA2. Its constructor, its destructor, IsValid and GetMutexHandle are left out, see src/o1/cRZMutex/RZMutex.cpp.
class cRZMutex
{
public:
	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
	virtual uint32_t TryLock();   // 0x00920A49
private:
	void *data;   // +0x04
};

// Watches a directory for changes (constructor 0x005C0EB0) and sends a message to its target. Only the functions that PreFrameWorkShutdown calls.
// The class and IsStarted have their Mac names; the names of the other two functions are ours.
class FileChangeNotification
{
public:
	bool IsStarted();   // 0x005C0D10
	bool Stop();        // 0x005C0D20
	bool Close();       // 0x005C0DC0, stops it and closes the handles
private:
	char unknown_0x00[0x28];
	void *mState;   // +0x28, its first byte tells whether the watch is started
};

struct ShutdownCallbackData { bool (*callback)(void *); void *data; };

class cSC4App : public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZWinMessageTarget, public cISC4App, public cGZApp
{
public:
	cSC4App(const char *name);   // 0x0044ACD0

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00449250
	virtual uint32_t AddRef();
	virtual uint32_t Release();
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
	virtual bool RegisterShutdownCallbackFunction(ShutdownCallback pfCallback, void *pUnknown);
	virtual bool UnregisterShutdownCallbackFunction(ShutdownCallback pfCallback, void *pUnknown);
	virtual bool DoMessage(cGZMessage &msg);   // 0x00451C30
	virtual bool DoMessage(cIGZMessage2 *msg);   // 0x00451ED0
	virtual bool DoWinMessage(cIGZWin *window, cGZMessage &message);   // 0x004559E0

	virtual bool RequestNewCity(cRZAutoRefCount<cISC4RegionalCity> *pCity);   // 0x00454370
	virtual bool RequestLoadCity();   // 0x00456910
	virtual bool RequestCloseCity(bool bShowConfirmPrompt);   // 0x00454C10
	virtual bool RequestSaveCity(bool bShowNotif, bool bFastSave);   // 0x00455AE0
	virtual bool RequestQuit(bool bShowDialog, bool bSaveFirst);   // 0x004546B0
	virtual bool RequestQuitFromRegion(bool bShowDialog);   // 0x00454800
	virtual bool RequestGoToRegionView(bool bShowDialog);   // 0x004543B0
	virtual bool LoadCity(const cRZString &szSaveFilePath, cRZAutoRefCount<cISC4RegionalCity> *pRegionalCity);   // 0x004555F0
	virtual bool CloseCity();   // 0x00455330
	virtual bool SaveCity(bool bFastSave);   // 0x00454DA0
	virtual bool SaveCity(const cIGZString &szSaveFilePath, bool bFastSave);   // 0x00455E20
	virtual void SavePreferences();   // 0x0044BDB0
	virtual int32_t GetAppState();
	virtual cIGZWin *GetMainWindow();
	virtual cISC4FeatureManager *GetFeatureManager();
	virtual cIGZCheatCodeManager *GetCheatCodeManager();
	virtual cISC4Nation *GetNation();
	virtual cISC4RegionalCity *GetRegionalCity();   // 0x0044B620
	virtual cISC4City *GetCity();
	virtual bool AddDynamicLibraryByName(const cIGZString &sName, cRZString *pBasePath, bool bIgnoreINI);   // 0x00451A10
	virtual bool AddDynamicLibraryByPath(const cIGZString &sPath, bool bIgnoreINI);   // 0x0044EAF0

	virtual bool Init();   // 0x0044C320
	virtual bool Shutdown();   // 0x0044A520
	virtual bool OnTick(uint32_t totalTickFrames);
	virtual ~cSC4App();   // 0x0044B5E0
	virtual bool PreFrameWorkInit();   // 0x00452360
	virtual bool PostFrameWorkInit();   // 0x00453240
	virtual bool PreFrameWorkShutdown();   // 0x004498C0
	virtual bool LoadRegistry();   // 0x004584A0

	virtual bool WindowSetup();
	virtual bool WindowShutdown();
	virtual void ReadPreferences();   // 0x0044BC50
	virtual void ReadCommandLine();   // 0x0044EED0
	virtual void SetupWinCtrlMgr();   // 0x0044D810
	virtual void ShutdownWinCtrlMgr();   // 0x00407990
	virtual void SetupFontSet();   // 0x00453A30
	virtual void FullGamePause(bool b);
	virtual void GainLoseFocus(bool b);
	virtual bool NewCity();   // 0x004548B0
	virtual bool Quit();   // 0x004544C0

	void AddCOMDirectors();   // 0x004493B0
	void FixStartupResolutionValuesIfNeeded(uint32_t &width, uint32_t &height);   // 0x0044CD70
	bool IsStartupResolutionOK(uint32_t width, uint32_t height);   // 0x0044BA80
	void DoPreferencesChanged(bool applySystemSettings);   // 0x0044CE40
	void LaunchExceptionReportUploader();   // 0x0044E980
	void FindAndPossiblyFixIniFiles();   // 0x0044FE70
	bool FindTestScript(cRZString &fileName);   // 0x00450100
	void AddSystemServices();   // 0x00450350
	int32_t AddCodePlugins(const cRZString &directory);   // 0x00451260
	void FindAndRegisterAllAvailableLanguages();   // 0x00451FD0
	bool SaveCityForObliteration(const cRZString &path);   // 0x00454510
	bool Write(cIGZOStream &stream, cIGZPersistDBSegment *segment) const;   // 0x004545D0
	bool Read(cIGZIStream &stream, cIGZPersistDBSegment *segment);   // 0x00454620
	void RegisterCityDBSegment(const cRZString &path);   // 0x00454B20
	void UnregisterCityDBSegment();   // 0x00454A10
	bool PartialCloseCity();   // 0x00454A60
	bool DoCityObliteration();   // 0x00454E50
	bool DoLoadCityUI(cRZString &name);   // 0x00456860
	bool SetupResources();   // 0x004572B0
	static void CreateDBSegmentCallback(const cIGZString &segmentID, const cIGZString &description, void *app);   // 0x00456BA0

	// The names of the members are ours, after the functions that return them.
	uint32_t mAppState;                          // +0x44, returned by GetAppState
	bool mQuitting;                              // +0x48, set by Quit
	cIGZWin *mMainWindow;                        // +0x4C
	cWinSC4App *mAppWindow;                      // +0x50
	cISC4Nation *mNation;                        // +0x54
	cRZAutoRefCount<cISC4RegionalCity> *mRegionalCity;   // +0x58
	cISC4City *mCity;                            // +0x5C
	char unknown_0x60[0x4];
	cRZString mAppName;                          // +0x64
	cRZString mAppDir;                           // +0x78
	cRZString mCDAppDir;                         // +0x8C
	cRZString mDataDir;                          // +0xA0
	cRZString mCDDataDir;                        // +0xB4
	cRZString mPluginDir;                        // +0xC8
	cRZString mCDPluginDir;                      // +0xDC
	cRZString field_0xF0;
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
	cISC4AnimationCoordinator *mAnimationCoordinator;    // +0x314
	cIGZCheatCodeManager *mCheatCodeManager;             // +0x318
	cSC4ToolTipManager *mToolTipManager;                 // +0x31C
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
	FileChangeNotification mPluginNotification;      // +0x5D4, PostFrameWorkInit starts both for the plug-in directories
	FileChangeNotification mUserPluginNotification;  // +0x600
	cISC4AudioDirector *mAudioDirector;          // +0x62C
	cRZAutoRefCount<cISC4RenderProperties> mRenderProperties;   // +0x630
	cIPrefStore *mPropertySystem;                // +0x634
	cRZAutoRefCount<cGZWinCommandSystemSupport> mWinCommands;     // +0x638
	cRZAutoRefCount<cGZToolCommandSystemSupport> mToolCommands;   // +0x63C
	cRZAutoRefCount<cGZMiscCommandSystemSupport> mMiscCommands;   // +0x640
	cRZAutoRefCount<cRZNetCommandGenerator> mNetCommands;         // +0x644
	cRZMutex mInstanceMutex;                     // +0x648, held while one copy of the game runs
	bool mDebugFunctionalityEnabled;             // +0x650
	bool mPopupDialogsEnabled;                   // +0x651
	cIGZPersistDBSegment *mCitySegment;          // +0x654, the save file of the city, see RegisterCityDBSegment
	char unknown_0x658[0x4];
	uint32_t mDriverID;                          // +0x65C, ReadCommandLine sets it
	void *mGlyphTextureManager;                  // +0x660
	cISCLua *mLuaInterpreter;                    // +0x664
	bool mRunFirstTimeAfterInstall;              // +0x668
	char unknown_0x669[0x7];
};

struct cSC4AppLayout   // checks at compile time, no code
{
	typedef char AtMainWindow[offsetof(cSC4App, mMainWindow) == 0x4C ? 1 : -1];
	typedef char AtRegionalCity[offsetof(cSC4App, mRegionalCity) == 0x58 ? 1 : -1];
	typedef char AtCrashReporter[offsetof(cSC4App, mCrashReporter) == 0x1E8 ? 1 : -1];
	typedef char AtToolTipManager[offsetof(cSC4App, mToolTipManager) == 0x31C ? 1 : -1];
	typedef char AtPreferences[offsetof(cSC4App, mPreferences) == 0x3B0 ? 1 : -1];
	typedef char AtRenderProperties[offsetof(cSC4App, mRenderProperties) == 0x630 ? 1 : -1];
	typedef char AtCitySegment[offsetof(cSC4App, mCitySegment) == 0x654 ? 1 : -1];
	typedef char AtGlyphTextureManager[offsetof(cSC4App, mGlyphTextureManager) == 0x660 ? 1 : -1];
};

#endif
