#include <string>
#include <vector>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

// cADVString_0043EC30 (ctor 0x417A30): a cSLString, 0x20 bytes, cRZString based
class cADVString_0043EC30 : public cRZString
{
public:
    cADVString_0043EC30(const char *s);            // 0x00417A30
    bool Load(int a, int b);              // 0x00603300
    bool ConvertTokens(int a, int b);     // 0x00602FB0
    char pad_0x14[0xc];
};
struct Info { unsigned char flags; char pad_0x1; short s; cRZString text; };
struct Repo_0043EC30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Info *Find(uint32_t id); virtual void Store(uint32_t id, Info *i); };
struct Rec_0043EC30 { char pad_0x0[0x30]; __int64 a; __int64 b; };
struct Cat_0043EC30 { V16 V16 V4 V4 virtual Rec_0043EC30 *Get(uint32_t id); };
struct cICOMLib_0043EC30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Make(uint32_t a, uint32_t b, void **out); };
cICOMLib_0043EC30 *GZCOM();
extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0
extern Repo_0043EC30 *DAT_00b43db4_0043EC30;
extern Cat_0043EC30 *DAT_00b43d68_0043EC30;
extern const char *PTR_s_advices_00b07e5c_0043EC30;
// the members that GetTrigger uses, +0x88 row and +0x8C GUID
struct cSC4RewardAdvice : cISC4Advice {
  char pad_0x4[0x84]; int m88; uint32_t m8c;
  virtual bool GetTrigger() const;
};

#pragma code_seg(".text$0043EC30")
bool cSC4RewardAdvice::GetTrigger() const
{
    cISC4AdvisorSystem *advisors = gAdvisorSystem;
    cSC4RewardAdvice *self = const_cast<cSC4RewardAdvice *>(this);
    advisors->PushContextAdvice(self);
    bool result = false;
    cISCLua *L = advisors->GetScriptingContext();
    Repo_0043EC30 *repo = DAT_00b43db4_0043EC30;
    Info info;
    Info *p = repo->Find(m8c);
    if (p)
    {
        info.flags = p->flags;
        info.s = p->s;
        info.text = p->text;
    }
    else
    {
        info.flags = 1;
        info.s = 0;
    }
    int top = L->GetTop();
    L->GetGlobal(PTR_s_advices_00b07e5c_0043EC30);
    L->GetN(-1);
    L->PushNumber((double)m88);
    L->GetTable(-2);
    if (!L->IsTable(-1))
    {
        L->SetTop(top);
        advisors->PopContextAdvice();
        return false;
    }
    L->PushString("condition");
    L->GetTable(-2);
    if (L->CallProtected(0, 1) == 0)
    {
        if (L->Type(-1) == 4)
        {
            const char *s = L->ToString(-1);
            cADVString_0043EC30 tmp_0043EC30(s);
            if (tmp_0043EC30.Load(1, 0))
            {
                tmp_0043EC30.ConvertTokens(0, 1);
                info.text.Copy(tmp_0043EC30);
                info.flags &= 0xfc;
            }
            else
            {
                info.text.FromChar(s);
                info.flags &= 0xfc;
            }
        }
        else if (L->IsNumber(-1))
        {
            int v = (int)L->ToNumber(-1);
            if (v == 0)
            {
                info.flags = info.flags & 0xfd | 1;
            }
            else if (v == 1)
            {
                if (!(info.flags & 4))
                {
                    result = true;
                    Rec_0043EC30 *c = DAT_00b43d68_0043EC30->Get(m8c);
                    cRZAutoRefCount<cISC4AdviceSubject> d;
                    GZCOM()->Make(0x6a26d049, 0x6a26d050, d.AsPPVoid());
                    __int64 a;
                    if (c)
                        a = c->a;
                    else
                        a = 0;
                    d->SetData1((int)a);
                    if (c)
                        a = c->b;
                    else
                        a = 0;
                    d->SetData2((int)a);
                    self->SetEventSubject(d);
                }
                info.flags = 6;
            }
        }
    }
    else
    {
        cRZString err;
        err.Sprintf("cSC4RewardAdvice::GetTrigger() -- error while executing a trigger script.\n Script GUID %0X.", m8c);
    }
    repo->Store(m8c, &info);
    L->SetTop(top);
    advisors->PopContextAdvice();
    if (result)
        result = !CheckFlags(0x80);
    return result;
}
#pragma code_seg()
