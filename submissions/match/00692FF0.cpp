#include <algorithm>
#include <string>
class cIGZUnknown
{
public:
    virtual bool QueryInterface(unsigned long riid, void** ppvObj) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
class cIGZString : public cIGZUnknown
{
public:
    virtual void FromChar(const char* s) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
    cRZString(const char* src);   // the game's out-of-line copy (0x408480)
    virtual ~cRZString() {}
    virtual bool QueryInterface(unsigned long riid, void** ppvObj);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void FromChar(const char* s);
protected:
    unsigned long refCount;
};
struct cIGZMessageServer2 {
    virtual void v00(); virtual void AddRef(); virtual void Release(); virtual void v0c(); virtual void v10();
    virtual void AddNotification(void* target, unsigned long msgType);
};
struct cISC4LandValueSimulator { virtual void v00(); virtual void AddRef(); };
struct cISC4OrdinanceSimulator { virtual void v00(); virtual void AddRef(); };
struct cISC4City {
    virtual void v00(); virtual void AddRef();
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual int GetDifficultyLevel();
};
struct cIGZAudio {
    virtual void v00(); virtual void AddRef();
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48();
    virtual void Register(void* target, int kind, cRZString& name, int flags);
};
struct cISC4TutorialRegistry {
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void AddName(unsigned long id, const cIGZString& name);
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual void AddTarget(void* target, unsigned long id);
};
struct cISC4Prefs {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50();
    virtual bool IsEnabled();
};
struct cISC4Counters {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void SetValue(unsigned long id, long value);
    virtual void SetLimit(unsigned long id, long value);
};
struct cIGZFramework2 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual bool GetSystemService(unsigned long clsid, unsigned long iid, void** out);
};
cIGZFramework2* RZGetFramework();
struct ServiceRef {
    void* p;
    void Reset();   // 0x424E70
};
struct Account {   // 0x80 bytes
    float bookBalance;
    float rate;
    __int64 months[12];
    __int64 total;
    __int64 taxBase;
    __int64 monthlyTax;
};
extern bool gBudgetFlag;
extern cIGZAudio* gAudio;
extern cIGZMessageServer2* gMsgServer;
extern cISC4City* gCity;
extern cISC4LandValueSimulator* gLandValueSimulator;
extern cISC4OrdinanceSimulator* gOrdinanceSimulator;
extern cISC4TutorialRegistry* gTutorial;
extern cISC4Prefs* gPrefs;
extern cISC4Counters* gCounters;
extern const char* gName1;
extern const char* gName2;
extern const char* gName3;
void RegisterBudgetVar(void* self, const char* name, int a, int b, int c, void* svc);
void RegisterInt64Var(__int64* var, const char* name, void* getter, void* self, int a, void* self2, void* svc);
long RegisterFunc(void* fn, const char* name, void* fn2, void* self, int a, void* self2, void* svc);
void BudgetGetFunds();
void BudgetDeposit();
struct cSC4BudgetSimulator {
    void* vt0; void* vt4; void* vt8;
    bool mInit; char p0d[7];
    bool m14; char p15[3];
    cISC4City* mCity;
    cIGZMessageServer2* mMessageServer;
    cISC4LandValueSimulator* mLandValueSimulator;
    cISC4OrdinanceSimulator* mOrdinanceSimulator;
    __int64 mTotalFunds;
    __int64 m30;
    char p38[0x70 - 0x38];
    Account mAccounts[12];
    char p670[0x678 - 0x670];
    bool m678; char p679[0x790 - 0x679];
    __int64* mStartingFunds;   // by difficulty level
    char p794[0x79c - 0x794];
    float m79c;
    char p7a0[0x820 - 0x7a0];
    float* m820;             // by difficulty level
    void LoadTuning();
    void ResetBudget();
    bool Init();
};
#pragma code_seg(".text$00692FF0")
bool cSC4BudgetSimulator::Init()
{
    if (!mInit)
    {
        mInit = true;
        if (!gBudgetFlag)
            gBudgetFlag = true;
        LoadTuning();
        cIGZAudio* audio = gAudio;
        cRZString name("cSC4BudgetSimulator");
        audio->Register((char*)this + 4, 0, name, 2);
        audio->Register((char*)this + 4, 6, name, 2);
        audio->Register((char*)this + 4, 4, name, 2);
        if (!mMessageServer)
        {
            mMessageServer = gMsgServer;
            mMessageServer->AddRef();
            mMessageServer->AddNotification((char*)this + 4, 0x26d31ec4);
            mMessageServer->AddNotification((char*)this + 4, 0x29222f02);
            mMessageServer->AddNotification((char*)this + 4, 0x8dac3e8);
            mMessageServer->AddNotification((char*)this + 4, 0x8dac3e7);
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
        cISC4TutorialRegistry* reg = gTutorial;
        if (reg)
        {
            reg->AddName(0xcbf31943, cRZString(gName1));
            reg->AddTarget((char*)this + 4, 0xcbf31943);
            reg->AddName(0x4ab87766, cRZString(gName2));
            reg->AddTarget((char*)this + 4, 0x4ab87766);
            if (gPrefs->IsEnabled())
            {
                reg->AddName(0x493f4fe6, cRZString(gName3));
                reg->AddTarget((char*)this + 4, 0x493f4fe6);
            }
        }
        if (!m14)
        {
            __int64& funds = mStartingFunds[mCity->GetDifficultyLevel()];
            mTotalFunds = funds;
            m30 = funds;
            ResetBudget();
            for (int i = 0; i < 12; i++)
            {
                mAccounts[i].bookBalance = m820[mCity->GetDifficultyLevel()];
                mAccounts[i].rate = m79c;
                std::fill_n(mAccounts[i].months, 12, (__int64)0);
                mAccounts[i].total = 0;
                mAccounts[i].taxBase = 0;
                mAccounts[i].monthlyTax = 0;
            }
            for (int i = 0; i < 12; i++)
                gCounters->SetLimit(i - 0x55455561, 0x16d);
            gCounters->SetValue(0x4a5ba3d0, (long)(mTotalFunds / 1000));
        }
        if (m678)
            mAccounts[8].bookBalance = m820[mCity->GetDifficultyLevel()];
        ServiceRef svc;
        svc.p = 0;
        cIGZFramework2* fw = RZGetFramework();
        if (fw)
            fw->GetSystemService(0xebe0e860, 0xe898ed03, &svc.p);
        RegisterBudgetVar(this, "budget", 0, 0, 0, svc.p);
        svc.Reset();
        svc.p = 0;
        fw = RZGetFramework();
        if (fw)
            fw->GetSystemService(0xebe0e860, 0xe898ed03, &svc.p);
        RegisterInt64Var(&mTotalFunds, "total_funds", (void*)BudgetGetFunds, this, 0, this, svc.p);
        svc.Reset();
        svc.p = 0;
        fw = RZGetFramework();
        if (fw)
            fw->GetSystemService(0xebe0e860, 0xe898ed03, &svc.p);
        RegisterFunc((void*)BudgetDeposit, "deposit_funds", (void*)BudgetDeposit, this, 0, this, svc.p);
        svc.Reset();
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
