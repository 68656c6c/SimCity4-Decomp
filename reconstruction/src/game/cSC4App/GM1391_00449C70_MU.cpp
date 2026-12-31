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
#include "cRZTimer.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cISC4App.h"
#include "cGZAppBase.h"
#include "cIGZWinMessageTarget.h"
#include "cRZThread.h"
#include "cSC4App.h"

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_00449C70() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq_00449C70(const cIGZMessage2 &other) const;
	virtual bool OpLess_00449C70(const cIGZMessage2 &other) const;
	virtual bool GetHasData1_00449C70() const;
	virtual uint32_t GetData1_00449C70() const;
	virtual void *GetVoid1_00449C70() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1_00449C70(void *data);
	virtual bool GetHasData2_00449C70() const;
	virtual uint32_t GetData2_00449C70() const;
	virtual void *GetVoid2_00449C70() const;
	virtual void SetData2_00449C70(uint32_t data);                // +0x40
	virtual void SetVoid2_00449C70(void *data);
	virtual bool GetHasData3_00449C70() const;
	virtual uint32_t GetData3_00449C70() const;
	virtual void *GetVoid3_00449C70() const;
	virtual void SetData3_00449C70(uint32_t data);                // +0x54
	virtual void SetVoid3_00449C70(void *data);
	virtual bool GetHasData4_00449C70() const;
	virtual uint32_t GetData4_00449C70() const;
	virtual void *GetVoid4_00449C70() const;
	virtual void SetData4_00449C70(uint32_t data);
	virtual void SetVoid4_00449C70(void *data);
	virtual bool GetHasString_00449C70() const;
	virtual bool GetString_00449C70(uint32_t iid, void **outPtr);
	virtual void SetString_00449C70(cIGZString *str);
	virtual bool GetHasIGZUnknown_00449C70() const;
	virtual cIGZUnknown *GetIGZUnknown_00449C70();
	virtual void SetIGZUnknown_00449C70(cIGZUnknown *unknown);    // +0x84
};
extern cIGZMessageServer2 *gMessageServer_00449C70;   // 0x00B43CCC

class cGlobalCA8_00449C70 : public cIGZUnknown { public: virtual void S3(); virtual void S4(); virtual void S5_00449C70(); virtual void S6_00449C70(); virtual void S7_00449C70(); virtual void S8(); virtual void S9_00449C70(); virtual void S10_00449C70(); virtual void S11_00449C70(); virtual void S12(); virtual void S13_00449C70(); virtual void S14_00449C70(); virtual void S15_00449C70(); virtual void S16(); virtual void S17_00449C70(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30_00449C70(); virtual void S31_00449C70(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_00449C70(); virtual void S38(); virtual void S39_00449C70(); virtual void S40(); virtual void S41_00449C70(); virtual void S42();  virtual void Slot43(); };
extern cGlobalCA8_00449C70 *gGlobalCA8_00449C70;   // 0x00B43CA8
class cGZMessage; class cIGZCheatCodeManager_00449C70; class cIGZGimexFactory_00449C70; class cIGZWin; class cISC4City;
class cISC4FeatureManager_00449C70; class cISC4Nation_00449C70; class cISC4Region_00449C70; class cISC4RegionalCity_00449C70;
class cISC4RenderProperties_00449C70; class cISCLua_00449C70; class cISCStringDetokenizer_00449C70; class cISLWinLocationSaver_00449C70;
class SC4NewCitySpecification_00449C70; class SC4Preferences_00449C70; class SC4String_00449C70;
template <typename T> class cRZAutoRefCount;

// Field offsets in the cISC4App-override functions are relative to the cISC4App subobject
// (full object + 0xC); the compiler adjusts them: AT is written in that frame.

// cSC4App: bases cIGZMessageTarget (+0, vtable 0xA86C2C), cIGZMessageTarget2 (+4), cIGZWinMessageTarget (+8),
// cISC4App (+0xC, 0xA86AF0), cGZApp (+0x10).
#pragma code_seg(".text$00449C70")
bool cSC4App::OnIdle(uint32_t)
{
	if (mTimer_0x360.GetElapsedTime() > 1000)
	{
		mTimer_0x360.Restart();
		uint32_t value;
		cRZTimer *t384 = &mTimer_0x390;
		if (t384->GetElapsedTime() >= 300)
		{
			value = 60;
			mTimer_0x378.Restart();
		}
		else
		{
			value = mTimer_0x378.GetElapsedTime();
			uint32_t limit = mTime_0x3A8;
			if (value <= limit)
				goto skip;

			mTimer_0x378.SetElapsedTime((unsigned __int64)(limit - mTime_0x3AC));
		}
		t384->Restart();
		if (cIGZMessageServer2 *server = gMessageServer_00449C70)
		{
			cIGZMessage2 *msg = new cIGZMessage2;
			if (msg)
				msg->AddRef();
			msg->SetType(0xBA44EB51);
			msg->SetData1(value);
			server->MessagePost(msg, false);
			msg->Release();
		}
	skip:
		if (mTimer_0x320.GetElapsedTime() > mTime_0x338)
		{
			mTimer_0x320.Restart();
			this->SavePreferences();
		}
		if (mTimer_0x340.GetElapsedTime() > mTime_0x358)
		{
			mTimer_0x340.Restart();
			if (cGlobalCA8_00449C70 *x = gGlobalCA8_00449C70)
				x->Slot43();
		}
	}
	if (mFlag5D1)
		cRZThread::SleepCurrentThread(250000);
	return false;
}


#pragma code_seg()














