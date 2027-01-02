#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISCLua.h"
#include "SC4MessageIDs.h"
typedef unsigned int uint;
extern void* PTR_FUN_00a80810_0041AAC0[];
extern char DAT_00b20d50_0041AAC0;
void __cdecl RZSTLFree_0041AAC0(void*);
struct cISC4CityArg_0041AAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char B58(); };
struct cIGZStringArg_0041AAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual const char* CStr(); };
struct cIGZMessage2_0041AAC0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual uint GetType(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual uint Get24(); virtual cISC4CityArg_0041AAC0* Get28();
  virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual cIGZStringArg_0041AAC0* Get3c();
};
struct cIGZMessage2 {
  virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(uint);
      virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
      virtual void vfn_0x28();
      virtual void SetData1(int);
  cIGZMessage2* Construct();
};
void* __cdecl AllocateMessage_0041AAC0(uint);
// cRZAutoRefCount constructor 0x004F20C0.
// codegen-only: its body (faithful to 0x004F20C0, not byte-verified here) is visible, so cl knows the holder does not escape (tested: declared only, 0.020)
struct cMessageHolder_0041AAC0 { cIGZMessage2* p; cMessageHolder_0041AAC0* Set(cIGZMessage2* message) { p = message; if (p) p->AddRef(); return this; } };
struct sStringData_0041AAC0 { char* b; char* e; char* c; };
// cRZString, constructors and destructor written out.
// codegen-only: the original inlines the destructor for `value` at the end and for the "guids" string, and calls it for
// all other strings; with the real cRZString (tested) cl calls it everywhere (0.102)
struct cValueString_0041AAC0 {
  void* vptr; sStringData_0041AAC0 s; int flag;
  cValueString_0041AAC0* Construct(const char*);
  void ConstructEmpty();
  void Destruct();
  const char* ToChar();
};
struct cTempString_0041AAC0 { void* vptr; sStringData_0041AAC0 s; int flag; cTempString_0041AAC0(const char*); ~cTempString_0041AAC0(); };
char __cdecl StringEquals_0041AAC0(sStringData_0041AAC0*, const char*);
uint __cdecl RZHexToULong_0041AAC0(const char*);
struct cRZCmdLine_0041AAC0 {
  char d[0x3c];
  void Construct(const char*);
  char IsSwitchPresent(cValueString_0041AAC0*, cValueString_0041AAC0*, int);
  char IsSwitchPresent(cValueString_0041AAC0*);
  char IsSwitchPresent(const cTempString_0041AAC0&, cValueString_0041AAC0*, int);
  char IsSwitchPresent(const cTempString_0041AAC0&);
  void Destruct();
};
struct cRZDate_0041AAC0 {
  void* vptr; int val;
  void Construct(int);
  int DayOfMonth();
  int Year();
  int Month();
  int InterfaceYear();   // 0x00912964, cGZDate_0041AAC0::Year on the cIGZDate part
};
struct cGZDate_0041AAC0 { char p[8]; cRZDate_0041AAC0 d; void Construct(); void Destruct(); };
extern cIGZMessageServer2* DAT_00b43ccc_0041AAC0;
extern cISC4City* DAT_00b43cec_0041AAC0;
struct cISC424HourClock {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10();
  virtual void GetStart(cRZDate_0041AAC0*); virtual void vfn_0x18(); virtual int Now();
      virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
      virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
      virtual void vfn_0x40(); virtual void vfn_0x44();
      virtual char Paused();
};
extern cISC424HourClock* DAT_00b43d5c_0041AAC0;
struct cStopwatch_0041AAC0 { uint ElapsedMilliseconds(); void Restart(); };
struct cISC4AdvisorSystem_0041AAC0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30();
  virtual void SetVar(const char*, double); virtual void vfn_0x38(); virtual void Post(uint, int);
  void PostTickMessage();
  void UpdateAdvisors(int);
  char ReloadScripts();
  char ReloadAdvisors();
};
inline bool IsStopwatchExpired_0041AAC0(cStopwatch_0041AAC0* t) { return t->ElapsedMilliseconds() > 500; }
struct cSC4AdvisorSystemTarget_0041AAC0 {
  char p0[0x24]; unsigned char field_0x24; char p1[0x1f]; int lastDate; char p2[0xc]; cISCLua* lua; char p3[4]; char reloadPending; char p4[0x2f]; cStopwatch_0041AAC0 timer;
  char DoMessage(cIGZMessage2_0041AAC0* msg);
};
#pragma code_seg(".text$0041AAC0")
char cSC4AdvisorSystemTarget_0041AAC0::DoMessage(cIGZMessage2_0041AAC0* msg)
{
    switch (msg->GetType())
    {
        case kSC4MessagePostCityInit:
        if (msg->Get28()->B58())
        {
            cISC4AdvisorSystem_0041AAC0* system = (cISC4AdvisorSystem_0041AAC0*)((char*)this - 4);
            system->PostTickMessage();
            if (lastDate < 1)
            {
                system->UpdateAdvisors(1);
            }
        }
        field_0x24 = 0;
        return 1;
        case 0x230e27ac:
        {
            uint command = msg->Get24();
            if (command == 0xaab7f42a)
            {
                DAT_00b20d50_0041AAC0 = !DAT_00b20d50_0041AAC0;
                return 1;
            }
            if (command != 0xa919d25e)
            {
                break;
            }
            cRZCmdLine_0041AAC0 arguments;
            arguments.Construct(msg->Get3c()->CStr());
            cValueString_0041AAC0 value;
            value.ConstructEmpty();
            char found;
            {
                cValueString_0041AAC0 t;
                found = arguments.IsSwitchPresent(t.Construct("guids"), &value, 1);
                t.vptr = PTR_FUN_00a80810_0041AAC0;
                if (t.s.b)
                {
                    RZSTLFree_0041AAC0(t.s.b);
                }
            }
            cMessageHolder_0041AAC0 holder;
            if (found)
            {
                char show = 0;
                if (StringEquals_0041AAC0(&value.s, "on"))
                {
                    show = 1;
                }
                else
                {
                    if (!StringEquals_0041AAC0(&value.s, "off"))
                    {
                        value.Destruct();
                        arguments.Destruct();
                        return 1;
                    }
                }
                {
                    void* p = AllocateMessage_0041AAC0(0x2c);
                    cIGZMessage2* created;
                    if (p)
                    {
                        created = ((cIGZMessage2*)p)->Construct();
                    }
                    else
                    {
                        created = 0;
                    }
                    holder.Set(created);
                }
                cIGZMessage2* message = holder.p;
                message->SetType(kSC4MessageAdvisors_AdviceDebugCheat_DebugShowGUID);
                message->SetData1(show != 0);
                DAT_00b43ccc_0041AAC0->MessagePost(message, 0);
                message->Release();
            }
            else
            {
                found = arguments.IsSwitchPresent(cTempString_0041AAC0("trigger"), &value, 1);
                if (found)
                {
                    void* p = AllocateMessage_0041AAC0(0x2c);
                    cIGZMessage2* created;
                    if (p)
                    {
                        created = ((cIGZMessage2*)p)->Construct();
                    }
                    else
                    {
                        created = 0;
                    }
                    holder.Set(created);
                    cIGZMessage2* message = holder.p;
                    message->SetType(kSC4MessageAdvisors_AdviceDebugCheat_DebugTrigger);
                    message->SetData1(RZHexToULong_0041AAC0(value.ToChar()));
                    DAT_00b43ccc_0041AAC0->MessagePost(message, 0);
                    message->Release();
                }
                else
                {
                    found = arguments.IsSwitchPresent(cTempString_0041AAC0("print"), &value, 1);
                    if (found)
                    {
                        void* p = AllocateMessage_0041AAC0(0x2c);
                        cIGZMessage2* created;
                        if (p)
                        {
                            created = ((cIGZMessage2*)p)->Construct();
                        }
                        else
                        {
                            created = 0;
                        }
                        holder.Set(created);
                        cIGZMessage2* message = holder.p;
                        message->SetType(kSC4MessageAdvisors_AdviceDebugCheat_DebugPrint);
                        message->SetData1(RZHexToULong_0041AAC0(value.ToChar()));
                        DAT_00b43ccc_0041AAC0->MessagePost(message, 0);
                        message->Release();
                    }
                    else
                    {
                        found = arguments.IsSwitchPresent(cTempString_0041AAC0("refresh"));
                        if (found)
                        {
                            void* p = AllocateMessage_0041AAC0(0x2c);
                            cIGZMessage2* created;
                            if (p)
                            {
                                created = ((cIGZMessage2*)p)->Construct();
                            }
                            else
                            {
                                created = 0;
                            }
                            holder.Set(created);
                            cIGZMessage2* message = holder.p;
                            message->SetType(kSC4MessageAdvisors_AdviceDebugCheat_DebugRefresh);
                            DAT_00b43ccc_0041AAC0->MessagePost(message, 0);
                            message->Release();
                        }
                        else
                        {
                            found = arguments.IsSwitchPresent(cTempString_0041AAC0("reload"));
                            if (found)
                            {
                                cISC4AdvisorSystem_0041AAC0* system = (cISC4AdvisorSystem_0041AAC0*)((char*)this - 4);
                                system->ReloadScripts();
                                system->ReloadAdvisors();
                            }
                        }
                    }
                }
            }
            value.vptr = PTR_FUN_00a80810_0041AAC0;
            if (value.s.b)
            {
                RZSTLFree_0041AAC0(value.s.b);
            }
            arguments.Destruct();
            return 1;
        }
        case kSC4MessageCityEstablished:
        {
            cISC4AdvisorSystem_0041AAC0* system = (cISC4AdvisorSystem_0041AAC0*)((char*)this - 4);
            system->Post(0xaa31a210, 0);
            system->PostTickMessage();
            if (lastDate >= 1)
            {
                break;
            }
            system->UpdateAdvisors(1);
            return 1;
        }
        case 0xca5501f2:
        {
            if (DAT_00b43cec_0041AAC0 && !DAT_00b43cec_0041AAC0->GetEstablished())
            {
                break;
            }
            cRZDate_0041AAC0 date;
            date.Construct(DAT_00b43d5c_0041AAC0->Now());
            if (date.val > lastDate)
            {
                lastDate = date.val;
                if (date.DayOfMonth() == 0x1c)
                {
                    lua->GetGCCount();
                    lua->GetGCThreshold();
                    lua->SetGCThreshold(0);
                    ((cISC4AdvisorSystem_0041AAC0*)((char*)this - 4))->UpdateAdvisors(1);
                }
                cISC4AdvisorSystem_0041AAC0* system = (cISC4AdvisorSystem_0041AAC0*)((char*)this - 4);
                system->SetVar("g_year", (double)(uint)date.Year());
                system->SetVar("g_month", (double)(uint)date.Month());
                system->SetVar("g_day", (double)(uint)date.DayOfMonth());
                system->SetVar("g_date", (double)(uint)date.val);
                cGZDate_0041AAC0 startDate;
                startDate.Construct();
                DAT_00b43d5c_0041AAC0->GetStart(&startDate.d);
                system->SetVar("g_year_count", (double)(uint)(date.Year() - startDate.d.InterfaceYear()));
                startDate.Destruct();
            }
            else
            {
                if (!(DAT_00b43d5c_0041AAC0->Paused() ? IsStopwatchExpired_0041AAC0(&timer) : false)) goto tick;
            }
            if (reloadPending)
            {
                cISC4AdvisorSystem_0041AAC0* system = (cISC4AdvisorSystem_0041AAC0*)((char*)this - 4);
                system->ReloadScripts();
                system->ReloadAdvisors();
            }
            ((cISC4AdvisorSystem_0041AAC0*)((char*)this - 4))->UpdateAdvisors(0);
            timer.Restart();
            tick:
            ((cISC4AdvisorSystem_0041AAC0*)((char*)this - 4))->PostTickMessage();
            break;
        }
    }
    return 1;
}
#pragma code_seg()
