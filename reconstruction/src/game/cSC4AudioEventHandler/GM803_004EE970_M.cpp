#include "SC4MessageIDs.h"
struct Qi { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Msg { virtual char QI(unsigned id, Qi** out); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type(); };
struct MsgSrv {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Add(void* who, unsigned id); virtual void Remove(void* who, unsigned id); };
struct MsgSrvPtr {
    MsgSrv* p;
    void Acquire();
    void Drop();
};
struct Stream {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void Stop(int a, int b); };
struct Clock { char unknown_0x00[0x28]; int f28; int f2c; };
struct RmMsg {
    virtual void vfn_0x00(); virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void SetType(unsigned id);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetData(int v);
    RmMsg* Ctor();
};
struct App {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char IsCity(); };
struct Sender { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Send(RmMsg* m, int a); };
void* RmMsgAlloc(unsigned n);
extern Clock* DAT_00b43dd8;
extern App* DAT_00b43cec;
extern Sender* DAT_00b43ccc;
struct AudioEv {
    char unknown_0x00[8];
    int m08;
    char unknown_0x0c[8];
    int m14;
    Stream* m18;
    char unknown_0x1c[8];
    int m24;
    int m28;
    char HandleCityInitShutdownMessages(Msg* m);
};
#pragma code_seg(".text$004EE970")
char AudioEv::HandleCityInitShutdownMessages(Msg* m)
{
    if (!m)
        return 0;
    Qi* q = 0;
    m->QI(0x65297976, &q);
    if (!q)
        return 0;
    if (!m14) {
        q->Release();
        return 0;
    }
    switch (m->Type()) {
    case kSC4MessagePreCityShutdown: {
        if (m18)
            m18->Stop(0, 0);
        MsgSrvPtr s;
        s.Acquire();
        void* me = &m08;
        s.p->Remove(me, 0xe94671eb);
        s.p->Remove(me, 0xe94671ed);
        s.p->Remove(me, 0x894671f6);
        s.p->Remove(me, kSC4MessageCrowdReactionResult);
        s.p->Remove(me, kSC4MessageAutomataPlaySFX);
        s.p->Remove(me, kSC4MessageAutomataStopSFX);
        s.p->Remove(me, kSC4MessageTypeDispatchFollow);
        s.p->Remove(me, kSC4MessageTypeDispatchActivate);
        s.p->Remove(me, kSC4MessageMySims_MySimMovedIn);
        s.p->Remove(me, kSC4MsgConstructionRoadCrewStart);
        s.p->Remove(me, 0xa9f10e45);
        s.Drop();
        break;
    }
    case kSC4MessagePostCityInit: {
        MsgSrvPtr s;
        s.Acquire();
        void* me = &m08;
        s.p->Add(me, 0xe94671eb);
        s.p->Add(me, 0xe94671ed);
        s.p->Add(me, 0x894671f6);
        s.p->Add(me, kSC4MessageCrowdReactionResult);
        s.p->Add(me, kSC4MessageAutomataPlaySFX);
        s.p->Add(me, kSC4MessageAutomataStopSFX);
        s.p->Add(me, kSC4MessageTypeDispatchFollow);
        s.p->Add(me, kSC4MessageTypeDispatchActivate);
        s.p->Add(me, kSC4MessageMySims_MySimMovedIn);
        s.p->Add(me, kSC4MsgConstructionRoadCrewStart);
        s.p->Add(me, 0xa9f10e45);
        if (!m18) {
            s.Drop();
            if (q)
                q->Release();
            return 0;
        }
        m24 = DAT_00b43dd8->f28;
        m28 = DAT_00b43dd8->f2c;
        if (DAT_00b43cec && DAT_00b43cec->IsCity()) {
            void* a = RmMsgAlloc(0x2c);
            RmMsg* r = a ? ((RmMsg*)a)->Ctor() : 0;
            r->AddRef();
            r->SetType(0x2a3ad653);
            r->SetData(0);
            DAT_00b43ccc->Send(r, 0);
            r->Release();
        }
        s.Drop();
        break;
    }
    }
    if (q)
        q->Release();
    return 1;
}
#pragma code_seg()



