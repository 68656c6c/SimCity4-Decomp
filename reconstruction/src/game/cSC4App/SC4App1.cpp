// cSC4App (SimCity 4 application object, Mac name cSC4App; clsid 0xCA263481). Multiple inheritance:
// +0 cIGZMessageTarget (primary, vtable 0xA86C2C), +4 cIGZMessageTarget2 (0xA86C1C), +8 cIGZWinMessageTarget
// (0xA86C0C), +0xC cISC4App (0xA86AF0, 71 slots in header order), +0x10 cGZApp (0xA86ABC/0xA86AA4/0xA86A68).
// Only methods are matched here; ctor 0x44ACD0, dtor 0x44B690
// and the vtables are not (cSC4App is only a partial class declaration).
#include <algorithm>
#include <stdlib.h>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cGZAppBase.h"
#include "cIGZWinMessageTarget.h"
#include "cISC4App.h"
#include "cSC4App.h"
#include "cGZWin.h"
#include "cISC4Nation.h"
#include "cIGZMessageServer.h"

class cIGZMessage2;
class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cIGZMessage2 &other) const;
	virtual bool OpLess(const cIGZMessage2 &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);                // +0x54
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC
// the first message server (0xB43CC8): slots 9 and 10 used by the pumps
extern cIGZMessageServer *gMessageServer1;   // 0x00B43CC8

cIGZFramework *RZGetFramework();  // 0x008793EC

// service pointer (game-code copy; its destructor is out of line)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame()
	{
		srv = 0;
		if (cIGZFramework *fw = RZGetFramework())
			fw->GetSystemService(srvid, iid, (void **)&srv);
	}
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
	T *operator->() const { return srv; }
protected:
	T *srv;
};
typedef cRZSysServPtrGame<cIGZMessageServer2, 0x652294C7, 0x04FA845B> cMessageServer2Ptr;
class cGZMessage; class cIGZCheatCodeManager; class cIGZGimexFactory; class cIGZWin; class cISC4City;
class cISC4FeatureManager; class cISC4Nation; class cISC4Region; class cISC4RegionalCity;
class cISC4RenderProperties; class cISCLua; class cISCStringDetokenizer; class cISLWinLocationSaver;
class SC4NewCitySpecification; class SC4Preferences; struct SC4VideoPreferences;
template <typename T> class cRZAutoRefCount;


// cSC4App: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget (+8),
// cISC4App (+0xC, 0xA86AF0), cGZApp (+0x10).
#pragma code_seg(".text$00449DC0")
void cSC4App::GetAppName(cIGZString &szNameOut) { szNameOut.FromChar(mAppName.c_str()); }
#pragma code_seg(".text$00449DE0")
void cSC4App::GetAppDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mAppDir.c_str()); }
#pragma code_seg(".text$00449E00")
void cSC4App::GetCDAppDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mCDAppDir.c_str()); }
#pragma code_seg(".text$00449E20")
void cSC4App::GetPluginDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mPluginDir.c_str()); }
#pragma code_seg(".text$00449E40")
void cSC4App::GetCDPluginDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mCDPluginDir.c_str()); }
#pragma code_seg(".text$00449E60")
void cSC4App::GetSkuSpecificDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mSkuDir.c_str()); }
#pragma code_seg(".text$00449E80")
void cSC4App::GetUserDataDirectory(cIGZString &szPathOut) { szPathOut.FromChar(mUserDataDir.c_str()); }

#define SUBDIR(addr, fn, member, lit, len) \
	__pragma(code_seg(".text$" #addr)) \
	void cSC4App::fn(cIGZString &szPathOut) \
	{ \
		if (member.empty()) \
		{ \
			GetUserDataDirectory(member); \
			cIGZString *s = &member; \
			s->Append(lit, len); \
			s->Append("\\", 1); \
		} \
		szPathOut.FromChar(member.c_str()); \
	}

struct SC4PreferencesStub { char pad[0x4A4]; bool mFullPause; };

#pragma code_seg(".text$00449320")
void cSC4App::EnableFullGamePauseOnAppFocusLoss(bool bEnable)
{
	((SC4PreferencesStub *)mPreferences)->mFullPause = bEnable;
	mFullPauseEnabled = bEnable;
}
#pragma code_seg(".text$004494A0")
SC4Preferences *cSC4App::GetPreferences(void) { return mPreferences; }
#pragma code_seg(".text$004494B0")
SC4NewCitySpecification *cSC4App::GetNewCitySpecification(void) { return (SC4NewCitySpecification *)&mNewCitySpecification[0]; }
#pragma code_seg(".text$004494C0")
bool cSC4App::GetDebugFunctionalityEnabled(void) { return mDebugFunctionalityEnabled; }
#pragma code_seg(".text$004494D0")
void cSC4App::SetDebugFunctionalityEnabled(bool b) { mDebugFunctionalityEnabled = b; }
#pragma code_seg(".text$004494E0")
bool cSC4App::GetPopupDialogsEnabled(void) { return mPopupDialogsEnabled; }
#pragma code_seg(".text$004494F0")
void cSC4App::SetPopupDialogsEnabled(bool b) { mPopupDialogsEnabled = b; }
#pragma code_seg(".text$0044B4A0")
cISC4Region *cSC4App::GetRegion(void) { return mNation->GetActiveRegion(); }
#pragma code_seg(".text$0044B4B0")
void *cSC4App::GetDebugConsole(void) { return mDebugConsole; }
#pragma code_seg(".text$0044B4C0")
cIGZGimexFactory *cSC4App::GetGimexFactory(void) { return mGimexFactory; }
#pragma code_seg(".text$0044B4D0")
cISCStringDetokenizer *cSC4App::GetStringDetokenizer(void) { return mStringDetokenizer; }
#pragma code_seg(".text$0044B4E0")
cISLWinLocationSaver *cSC4App::GetWinLocationSaver(void) { return mWinLocationSaver; }
#pragma code_seg(".text$0044B4F0")
cRZString *cSC4App::GetExceptionReportsDirectory2(void) const { return const_cast<cRZString *>(&mCrashReporter.name0); }
#pragma code_seg(".text$0044B500")
void *cSC4App::GetGlyphTextureManager(void) { return mGlyphTextureManager; }
#pragma code_seg(".text$0044B510")
void *cSC4App::GetTutorialRegistry(void) { return (void *)&mTutorialRegistry[0]; }
#pragma code_seg(".text$0044B520")
bool cSC4App::IsRunFirstTimeAfterInstall(void) { return mRunFirstTimeAfterInstall; }
#pragma code_seg(".text$0044B660")
cISC4RenderProperties *cSC4App::GetRenderProperties(void) { return mRenderProperties; }
#pragma code_seg(".text$0044B670")
cISCLua *cSC4App::GetLuaInterpreter(void) { return mLuaInterpreter; }
SUBDIR(00449EA0, GetUserPluginDirectory, mUserPluginDir, "Plugins", 7)
SUBDIR(00449F00, GetRegionsDirectory, mRegionsDir, "Regions", 7)
SUBDIR(00449F60, GetMySimDirectory, mMySimDir, "MySim", 5)
SUBDIR(00449FC0, GetAlbumDirectory, mAlbumDir, "Albums", 6)
SUBDIR(0044A020, GetHTTPCacheDirectory, mHTTPCacheDir, "HTTPCache", 9)
SUBDIR(0044A080, GetTempDirectory, mTempDir, "Temp", 4)
SUBDIR(0044A0E0, GetExceptionReportsDirectory, mExceptionDir, "Exception Reports", 17)

#pragma code_seg(".text$0044A140")
void cSC4App::GetTestScriptDirectory(cIGZString &szPathOut)
{
	if (mTestScriptDir.empty())
	{
		GetDataDirectory(mTestScriptDir, -1);
		cIGZString *s = &mTestScriptDir;
		s->Append("Scripts", 7);
		s->Append("\\", 1);
		s->Append("TestScripts", 11);
		s->Append("\\", 1);
	}
	szPathOut.FromChar(mTestScriptDir.c_str());
}

#pragma code_seg(".text$0044A900")
void cSC4App::GetAppIniFileName(cIGZString &szPathOut)
{
	if (mAppName.size() != 0)
	{
		szPathOut.FromChar(mAppName.c_str());
		szPathOut.Append(".ini", 4);
	}
	else
		szPathOut.FromChar("SimCity 4.ini");
}
#pragma code_seg(".text$0044A940")
void cSC4App::GetAppPreferencesFileName(cIGZString &szPathOut)
{
	if (mAppName.size() != 0)
	{
		szPathOut.FromChar(mAppName.c_str());
		szPathOut.Append(".cfg", 4);
	}
	else
		szPathOut.FromChar("SimCity 4.cfg");
}
#pragma code_seg(".text$00449AF0")
void cSC4App::PostCityMessage(cISC4City *city, uint32_t type, uint32_t d1, uint32_t d2, bool post)
{
	cIGZMessageServer2 *server = gMessageServer;
	if (!server)
		return;
	cIGZMessage2 *msg = new cIGZMessage2;
	if (msg)
		msg->AddRef();
	msg->SetType(type);
	msg->SetVoid1(city);
	msg->SetIGZUnknown((cIGZUnknown *)city);
	msg->SetData2(d1);
	msg->SetData3(d2);
	if (post)
		server->MessagePost(msg, false);
	else
		server->MessageSend(msg);
	msg->Release();
}

#pragma code_seg(".text$00449BA0")
void cSC4App::PostSC4AppMessage(uint32_t type, bool post)
{
	cMessageServer2Ptr server;
	if (server)
	{
		cIGZMessage2 *msg = new cIGZMessage2;
		if (msg)
			msg->AddRef();
		msg->SetType(type);
		msg->SetVoid1(static_cast<cISC4App *>(this));
		msg->SetIGZUnknown(static_cast<cISC4App *>(this));
		if (post)
			server->MessagePost(msg, false);
		else
			server->MessageSend(msg);
		msg->Release();
	}
}
#pragma code_seg(".text$004499F0")
void cSC4App::RunMessageServerPump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime)
{
	cIGZMessageServer *server = gMessageServer1;
	if (server)
	{
		cRZTimer timer(4);
		timer.Start();
		for (uint32_t i = 0; i < dwMaxMessages; i++)
		{
			if (!server->GetMessageQueueSize())
				break;
			server->OnTick(0);
			if (i > dwMinMessages && timer.GetElapsedTime() > dwMaxTime)
				break;
		}
	}
}

#pragma code_seg(".text$00449A70")
void cSC4App::RunMessageServer2Pump(uint32_t dwMinMessages, uint32_t dwMaxMessages, uint32_t dwMaxTime)
{
	cIGZMessageServer *server = (cIGZMessageServer *)gMessageServer;
	if (server)
	{
		cRZTimer timer(4);
		timer.Start();
		for (uint32_t i = 0; i < dwMaxMessages; i++)
		{
			if (!server->GetMessageQueueSize())
				break;
			server->OnTick(0);
			if (i > dwMinMessages && timer.GetElapsedTime() > dwMaxTime)
				break;
		}
	}
}

struct SC4VideoPreferences
{
	uint8_t b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, bA, bB, bC;
	uint8_t pad[3];
	uint32_t width, height, depth;
	uint8_t b1C;
};
class cIPrefStore : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5();
	virtual void Set(int index, uint32_t value);   // +0x18
	virtual uint32_t Get(int index);               // +0x1C
};

#pragma code_seg(".text$0044A1C0")
void cSC4App::ApplyVideoPreferences(const SC4VideoPreferences &p)
{
	mPropertySystem->Set(0, p.b1);
	mPropertySystem->Set(1, p.b2);
	mPropertySystem->Set(2, p.b3);
	mPropertySystem->Set(3, p.b4);
	mPropertySystem->Set(6, p.b7);
	mPropertySystem->Set(4, p.b5);
	mPropertySystem->Set(5, p.b6);
	mPropertySystem->Set(8, p.b9);
	mPropertySystem->Set(7, p.b8);
	mPropertySystem->Set(9, p.bA);
	mPropertySystem->Set(10, p.bC);
	mPropertySystem->Set(15, p.b1C);
	cMessageServer2Ptr server;
	if (server)
	{
		cIGZMessage2 *msg = new cIGZMessage2;
		if (msg)
			msg->AddRef();
		msg->SetType(0xC9F775BB);
		server->MessagePost(msg, false);
		msg->Release();
	}
}

#pragma code_seg(".text$0044A330")
void cSC4App::GetAutoVideoPreferences(SC4VideoPreferences &p)
{
	p.b1 = (uint8_t)mPropertySystem->Get(0);
	p.b2 = (uint8_t)mPropertySystem->Get(1);
	p.b3 = (uint8_t)mPropertySystem->Get(2);
	p.b4 = (uint8_t)mPropertySystem->Get(3);
	p.b7 = (uint8_t)mPropertySystem->Get(6);
	p.b5 = (uint8_t)mPropertySystem->Get(4);
	p.b6 = (uint8_t)mPropertySystem->Get(5);
	p.b9 = (uint8_t)mPropertySystem->Get(8);
	p.b8 = (uint8_t)mPropertySystem->Get(7);
	p.bA = (uint8_t)mPropertySystem->Get(9);
	p.bC = (uint8_t)mPropertySystem->Get(10);
	p.bB = 1;
	p.b1C = (uint8_t)mPropertySystem->Get(15);
	switch (mPropertySystem->Get(11))
	{
	case 0:
		p.width = 800;
		p.height = 600;
		break;
	case 1:
		p.width = 1024;
		p.height = 768;
		break;
	case 2:
		p.width = 1280;
		p.height = 1024;
		break;
	case 3:
		p.width = 1600;
		p.height = 1200;
		break;
	}
	switch (mPropertySystem->Get(12))
	{
	case 0:
		p.depth = 16;
		break;
	case 1:
		p.depth = 32;
		break;
	}
}
class cIService913D7A : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void GetLanguageDirectory(cIGZString *out, int arg);   // +0x3C (name inferred)
};
cIService913D7A *RZGetService913D7A();   // 0x00913D7A

#pragma code_seg(".text$0044BF90")
void cSC4App::GetDataDirectory(cIGZString &szPathOut, int32_t index)
{
	szPathOut.FromChar(mDataDir.c_str());
	if (index >= 0)
	{
		cRZString language("English");
		RZGetService913D7A()->GetLanguageDirectory(&language, 0);
		szPathOut.Append(language);
		szPathOut.Append("\\", 1);
	}
}

#pragma code_seg(".text$0044C010")
void cSC4App::GetCDDataDirectory(cIGZString &szPathOut, int32_t index)
{
	szPathOut.FromChar(mCDDataDir.c_str());
	if (index >= 0)
	{
		cRZString language("English");
		RZGetService913D7A()->GetLanguageDirectory(&language, 0);
		szPathOut.Append(language);
		szPathOut.Append("\\", 1);
	}
}

#pragma code_seg(".text$0044C090")
void cSC4App::GetAppPreferencesFilePath(cIGZString &szPathOut)
{
	cRZString fileName;
	GetAppPreferencesFileName(fileName);
	szPathOut.FromChar(mUserDataDir.data(), mUserDataDir.size());
	szPathOut.Append(fileName.data(), fileName.size());
}

bool RZFileExists(const cRZString &path);   // 0x00919E96

#pragma code_seg(".text$0044D570")
void cSC4App::GetAppIniFilePath(cIGZString &szPathOut)
{
	cRZString fileName;
	GetAppIniFileName(fileName);

	cRZString path(mAppDir + fileName);
	if (RZFileExists(path))
	{
		szPathOut.Copy(path);
	}
	else
	{
		szPathOut.FromChar(mUserDataDir.data(), mUserDataDir.size());
		szPathOut.Append(fileName.data(), fileName.size());
	}
}

#pragma code_seg(".text$0044C130")
bool cSC4App::RegisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown)
{
	ShutdownCallbackData d = { pfCallback, pUnknown };
	mShutdownCallbacks.push_back(d);
	return true;
}
inline bool operator==(const ShutdownCallbackData &a, const ShutdownCallbackData &b) { return a.callback == b.callback && a.data == b.data; }

#pragma code_seg(".text$0044A980")
bool cSC4App::UnregisterShutdownCallbackFunction(bool (*pfCallback)(void *), void *pUnknown)
{
	ShutdownCallbackData d = { pfCallback, pUnknown };
	std::list<ShutdownCallbackData> &callbacks = mShutdownCallbacks;
	std::list<ShutdownCallbackData>::iterator it = std::find(callbacks.begin(), callbacks.end(), d);
	if (it != callbacks.end())
	{
		callbacks.erase(it);
		return true;
	}
	return false;
}

class cWinSC4App : public cGZWin
{
public:
	cWinSC4App(cSC4App *app);   // 0x004E0EE0
	char unknown_0xD8[0x158 - 0xD8];
};
void __cdecl FUN_005F91C0(bool a, int b, int c, int d, int e);

#pragma code_seg(".text$00449420")
bool cSC4App::WindowSetup()
{
	if (!mAppWindow)
	{
		mAppWindow = new cWinSC4App(this);
		mMainWindow->ChildAdd(mAppWindow);
	}
	mMainWindow->ShowWindow();
	return true;
}

#pragma code_seg(".text$00449470")
bool cSC4App::WindowShutdown()
{
	if (mAppWindow)
	{
		mMainWindow->ChildDelete(mAppWindow);
		mAppWindow = 0;
	}
	mMainWindow = 0;
	return true;
}

#pragma code_seg(".text$00449380")
void cSC4App::FullGamePause(bool b)
{
	if (mFlag5D1 != b)
	{
		mFlag5D1 = b;
		FUN_005F91C0(b, 1, 1, 1, 1);
	}
}
#pragma code_seg()
