// cSC4BudgetSimulator::Init (0x00692FF0): joins the simulator, the messages and the cheats, sets the first funds and the
// tax groups by difficulty level, and makes the budget known to the scripts. Names inferred where no shared header has them.
#include <algorithm>
#include <string>
#include "cRZString.h"
#include "cIGZCheatCodeManager.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4App.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4Simulator.h"
#include "SC4MessageIDs.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

// Smart pointer to a system service, as in 0x00594A30: the constructor looks the service up.
template <class T, uint32_t interfaceID, uint32_t serviceID>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame() : service(0)
	{
		if (cIGZFramework *framework = RZGetFramework())
			framework->GetSystemService(serviceID, interfaceID, (void **)&service);
	}
	~cRZSysServPtrGame();          // 0x00424E70
	operator T *() const { return service; }
private:
	T *service;
};
class cIGZLua5;
typedef cRZSysServPtrGame<cIGZLua5, 0xe898ed03, 0xebe0e860> cLuaServicePtr;

extern bool DAT_00b47b70;
extern cISC4Simulator *gSimulator;                       // 0x00B43D5C
extern cIGZMessageServer2 *gMessageServer;               // 0x00B43CCC
extern cISC4City *gCity;                                 // 0x00B43CEC
extern cISC4LandValueSimulator *gLandValueSimulator;     // 0x00B43D88
extern cISC4OrdinanceSimulator *gOrdinanceSimulator;     // 0x00B43D90
extern cIGZCheatCodeManager *gCheatCodeManager;          // 0x00B43CAC
extern cISC4App *gApp;                                   // 0x00B43C94
extern cISC4HistoryWarehouse *gHistoryWarehouse;         // 0x00B43DC0
extern const char *kRiskyMoneyCheat;                     // 0x00B0D1A8
extern const char *kWeaknessPaysCheat;                   // 0x00B0D1AC
extern const char *kMoolahCheat;                         // 0x00B0D1B0

enum { kTaxGroupCount = 12, kMonthCount = 12 };

struct tTaxGroup   // 0x80 bytes
{
	float taxRate;
	float neutralTaxRate;
	int64_t months[kMonthCount];
	int64_t total;
	int64_t taxBase;
	int64_t monthlyTax;
};

class cSC4BudgetSimulator : public cISC4BudgetSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool Init();
	void ReadSimulatorTunableValues();   // 0x00692210
	void PostFundsChanged();             // 0x0068FE10

private:
	bool mInitialized;                               // +0x0C
	uint8_t pad_0x0d[0x14 - 0x0d];
	bool field_0x14;                                 // +0x14
	cISC4City *mCity;                                // +0x18
	cIGZMessageServer2 *mMessageServer;              // +0x1C
	cISC4LandValueSimulator *mLandValueSimulator;    // +0x20
	cISC4OrdinanceSimulator *mOrdinanceSimulator;    // +0x24
	int64_t mTotalFunds;                             // +0x28
	int64_t field_0x30;                              // the funds at the start
	uint8_t pad_0x38[0x70 - 0x38];
	tTaxGroup mTaxGroups[kTaxGroupCount];            // +0x70
	uint8_t pad_0x670[0x678 - 0x670];
	bool field_0x678;
	uint8_t pad_0x679[0x790 - 0x679];
	int64_t *mStartingFunds;                         // +0x790, by difficulty level
	uint8_t pad_0x794[0x79c - 0x794];
	float mNeutralTaxRate;                           // +0x79C
	uint8_t pad_0x7a0[0x820 - 0x7a0];
	float *mStartingTaxRates;                        // +0x820, by difficulty level
};

void RegisterScriptObject(cSC4BudgetSimulator *object, const char *name, int first, int second, int third, cIGZLua5 *lua);   // 0x0068C180
void RegisterScriptField(int64_t *field, const char *name, void (*function)(), cSC4BudgetSimulator *object, int kind,
	cSC4BudgetSimulator *context, cIGZLua5 *lua);   // 0x00524970
void RegisterScriptFunction(void (*table)(), const char *name, void (*function)(), cSC4BudgetSimulator *object, int first,
	cSC4BudgetSimulator *context, cIGZLua5 *lua);   // 0x0058DE80
void ScriptTotalFunds();    // 0x0068FFB0
void ScriptDepositFunds();  // 0x00690030

#pragma code_seg(".text$00692FF0")
bool cSC4BudgetSimulator::Init()
{
	if (!mInitialized)
	{
		mInitialized = true;
		if (!DAT_00b47b70)
			DAT_00b47b70 = true;
		ReadSimulatorTunableValues();
		cISC4Simulator *simulator = gSimulator;
		cRZString name("cSC4BudgetSimulator");
		simulator->AddAgent(this, 0, name, 2);
		simulator->AddAgent(this, 6, name, 2);
		simulator->AddAgent(this, 4, name, 2);
		if (!mMessageServer)
		{
			mMessageServer = gMessageServer;
			mMessageServer->AddRef();
			mMessageServer->AddNotification(this, kSC4MessageCityEstablished);
			mMessageServer->AddNotification(this, kSC4MessageToggleBudgetDialog);
			mMessageServer->AddNotification(this, 0x8dac3e8);
			mMessageServer->AddNotification(this, 0x8dac3e7);
		}
		if (!mCity)
		{
			mCity = gCity;
			mCity->AddRef();
		}
		if (!mLandValueSimulator)
		{
			mLandValueSimulator = gLandValueSimulator;
			mLandValueSimulator->AddRef();
		}
		if (!mOrdinanceSimulator)
		{
			mOrdinanceSimulator = gOrdinanceSimulator;
			mOrdinanceSimulator->AddRef();
		}
		if (cIGZCheatCodeManager *cheats = gCheatCodeManager)
		{
			cheats->RegisterCheatCode(0xcbf31943, cRZString(kRiskyMoneyCheat));
			cheats->AddNotification2(this, 0xcbf31943);
			cheats->RegisterCheatCode(0x4ab87766, cRZString(kWeaknessPaysCheat));
			cheats->AddNotification2(this, 0x4ab87766);
			if (gApp->GetDebugFunctionalityEnabled())
			{
				cheats->RegisterCheatCode(0x493f4fe6, cRZString(kMoolahCheat));
				cheats->AddNotification2(this, 0x493f4fe6);
			}
		}
		if (!field_0x14)
		{
			int64_t &funds = mStartingFunds[mCity->GetDifficultyLevel()];
			mTotalFunds = funds;
			field_0x30 = funds;
			PostFundsChanged();
			for (int i = 0; i < kTaxGroupCount; i++)
			{
				mTaxGroups[i].taxRate = mStartingTaxRates[mCity->GetDifficultyLevel()];
				mTaxGroups[i].neutralTaxRate = mNeutralTaxRate;
				for (int month = 0; month < kMonthCount; month++)
					mTaxGroups[i].months[month] = 0;
				mTaxGroups[i].total = 0;
				mTaxGroups[i].taxBase = 0;
				mTaxGroups[i].monthlyTax = 0;
			}
			for (int i = 0; i < kTaxGroupCount; i++)
				gHistoryWarehouse->SetHistoryDataQueueLength(0xaabaaa9f + i, 365);
			gHistoryWarehouse->RecordHistoryData(0x4a5ba3d0, (int32_t)(mTotalFunds / 1000));
		}
		if (field_0x678)
			mTaxGroups[8].taxRate = mStartingTaxRates[mCity->GetDifficultyLevel()];
		RegisterScriptObject(this, "budget", 0, 0, 0, cLuaServicePtr());
		RegisterScriptField(&mTotalFunds, "total_funds", ScriptTotalFunds, this, 0, this, cLuaServicePtr());
		RegisterScriptFunction(ScriptDepositFunds, "deposit_funds", ScriptDepositFunds, this, 0, this, cLuaServicePtr());
	}
	return true;
}
#pragma code_seg()
