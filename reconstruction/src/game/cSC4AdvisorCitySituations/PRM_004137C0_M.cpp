#include <string>
#include <set>
#include "cISC4Advice.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

// ---- stand-in service interfaces (only the used slots)
class cIMySimQ : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
	virtual uint32_t GetFlagsX() = 0;    // +0x38
};

class cSimSubB : public cIGZUnknown
{
public:
	virtual void R03() = 0;
	virtual void R04() = 0;
	virtual void R05() = 0;
	virtual void R06() = 0;
	virtual void R07() = 0;
	virtual void R08() = 0;
	virtual void R09() = 0;
	virtual void R10() = 0;
	virtual void R11() = 0;
	virtual void R12() = 0;
	virtual void R13() = 0;
	virtual void R14() = 0;
	virtual void R15() = 0;
	virtual void R16() = 0;
	virtual void R17() = 0;
	virtual void R18() = 0;
	virtual void R19() = 0;
	virtual void R20() = 0;
	virtual void R21() = 0;
	virtual void R22() = 0;
	virtual void R23() = 0;
	virtual void R24() = 0;
	virtual void R25() = 0;
	virtual void R26() = 0;
	virtual void R27() = 0;
	virtual void R28() = 0;
	virtual void R29() = 0;
	virtual void R30() = 0;
	virtual void R31() = 0;
	virtual void R32() = 0;
	virtual void R33() = 0;
	virtual void R34() = 0;
	virtual void R35() = 0;
	virtual void R36() = 0;
	virtual void R37() = 0;
	virtual void R38() = 0;
	virtual void R39() = 0;
	virtual void R40() = 0;
	virtual void R41() = 0;
	virtual void R42() = 0;
	virtual void R43() = 0;
	virtual void R44() = 0;
	virtual void R45() = 0;
	virtual void R46() = 0;
	virtual void R47() = 0;
	virtual void R48() = 0;
	virtual void R49() = 0;
	virtual void R50() = 0;
	virtual void R51() = 0;
	virtual void R52() = 0;
	virtual void R53() = 0;
	virtual void R54() = 0;
	virtual void R55() = 0;
	virtual void R56() = 0;
	virtual void R57() = 0;
	virtual void R58() = 0;
	virtual void R59() = 0;
	virtual void R60() = 0;
	virtual void R61() = 0;
	virtual void R62() = 0;
	virtual void R63() = 0;
	virtual void R64() = 0;
	virtual void R65() = 0;
	virtual void R66() = 0;
	virtual void R67() = 0;
	virtual void Q68() = 0;   // +0x110
};
class cSimSubA : public cIGZUnknown
{
public:
	virtual void R03() = 0;
	virtual void R04() = 0;
	virtual void R05() = 0;
	virtual void R06() = 0;
	virtual void R07() = 0;
	virtual void R08() = 0;
	virtual void R09() = 0;
	virtual void R10() = 0;
	virtual void R11() = 0;
	virtual cSimSubB *M12(void *out) = 0;   // +0x30
};
class cSimMgrS : public cIGZUnknown
{
public:
	virtual void P03() = 0;
	virtual void P04() = 0;
	virtual void P05() = 0;
	virtual void P06() = 0;
	virtual void P07() = 0;
	virtual void P08() = 0;
	virtual void P09() = 0;
	virtual void P10() = 0;
	virtual void P11() = 0;
	virtual void P12() = 0;
	virtual void P13() = 0;
	virtual void P14() = 0;
	virtual void P15() = 0;
	virtual void P16() = 0;
	virtual void P17() = 0;
	virtual void P18() = 0;
	virtual void P19() = 0;
	virtual void P20() = 0;
	virtual void P21() = 0;
	virtual void P22() = 0;
	virtual void P23() = 0;
	virtual void P24() = 0;
	virtual void P25() = 0;
	virtual void P26() = 0;
	virtual void P27() = 0;
	virtual void P28() = 0;
	virtual void P29() = 0;
	virtual void P30() = 0;
	virtual void P31() = 0;
	virtual void P32() = 0;
	virtual void P33() = 0;
	virtual void P34() = 0;
	virtual void P35() = 0;
	virtual void P36() = 0;
	virtual void P37() = 0;
	virtual void P38() = 0;
	virtual void P39() = 0;
	virtual void P40() = 0;
	virtual void P41() = 0;
	virtual void P42() = 0;
	virtual void P43() = 0;
	virtual void P44() = 0;
	virtual void P45() = 0;
	virtual void P46() = 0;
	virtual void P47() = 0;
	virtual void P48() = 0;
	virtual void P49() = 0;
	virtual void P50() = 0;
	virtual void P51() = 0;
	virtual void P52() = 0;
	virtual void P53() = 0;
	virtual void P54() = 0;
	virtual void P55() = 0;
	virtual void P56() = 0;
	virtual void P57() = 0;
	virtual void P58() = 0;
	virtual void P59() = 0;
	virtual void P60() = 0;
	virtual void P61() = 0;
	virtual void P62() = 0;
	virtual void P63() = 0;
	virtual void P64() = 0;
	virtual void P65() = 0;
	virtual void P66() = 0;
	virtual void P67() = 0;
	virtual void P68() = 0;
	virtual void P69() = 0;
	virtual void P70() = 0;
	virtual cSimSubA *P71() = 0;   // +0x11C
};
extern cSimMgrS *gSimMgrS;   // 0x00B43CEC

class cSC4AdvisorCitySituations : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCitySituations() {}
	virtual ~cSC4AdvisorCitySituations() {}
	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual uint32_t GetGZCLSID();
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual bool RetireAdvice(cISC4Advice *advice);
	virtual void UpdateMySimAdvices();
};
#pragma code_seg(".text$004137C0")
void cSC4AdvisorCitySituations::UpdateMySimAdvices()
{
    cSimSubA *a = gSimMgrS->P71();
    if (a)
    {
        int32_t buf;
        cSimSubB *b = a->M12(&buf);
        if (b)
        {
            b->Q68();
        }
        int n = (int)mAdvices.size();
        int i = 0;
        while (i < n)
        {
            cAdviceInfo *entry = &mAdvices[i];
            cRZAutoRefCount<cIMySimQ> mysim;
            int32_t dummy = 0;
            if (entry->advice && entry->advice->QueryInterface(0x6BEB1E8A, mysim.AsPPVoid()))
            {
                if ((mysim->GetFlagsX() & 0x20))
                {
                    if (entry->advice->GetTrigger())
                    {
                        mCurrentAdvices[entry->advice] = i;
                        on_advice_activation(*entry);
                    }
                    else
                    {
                        std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator it = mCurrentAdvices.find(entry->advice);
                        if (it != mCurrentAdvices.end())
                        {
                            mCurrentAdvices.erase(it);
                        }
                        on_advice_deactivation(*entry);
                    }
                }
            }
            ++i;
        }
    }
}
#pragma code_seg()
