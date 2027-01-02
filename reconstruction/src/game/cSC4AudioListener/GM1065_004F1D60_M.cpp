#include "gzcom.h"
#include "SC4MessageIDs.h"
struct IMsg_4f1 : cIGZUnknown { virtual void v3(); virtual unsigned GetType(); };
struct INotif_4f1 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool Add(void*, unsigned); virtual bool Remove(void*, unsigned); };
struct ARC_4f1 { cIGZUnknown* p; ARC_4f1& operator=(cIGZUnknown*); };
extern cIGZUnknown* DAT_00b43cb8;
char FUN_004f14b0();
struct L_4f1 {
    char unknown_0x00[0x74]; ARC_4f1 m74; INotif_4f1* m78;
    void ReadTuning(); void CalcZoom();
    bool HandleCityInitShutdownMessages(IMsg_4f1* msg);
};
#pragma code_seg(".text$004F1D60")
bool L_4f1::HandleCityInitShutdownMessages(IMsg_4f1* msg)
{
    if (msg) {
        cIGZUnknown* p = 0;
        msg->QueryInterface(0x65297976, (void**)&p);
        if (p) {
            switch (msg->GetType()) {
            case kSC4MessagePostCityInit:
                m74 = DAT_00b43cb8;
                if (!m74.p) {
                    if (p) p->Release();
                    return false;
                }
                m78->Add(this, kSC4MessageViewZRChange3);
                m78->Add(this, kSC4MessageViewTChange3);
                ReadTuning();
                CalcZoom();
                FUN_004f14b0();
                break;
            case kSC4MessagePreCityShutdown:
                m78->Remove(this, kSC4MessageViewZRChange3);
                m78->Remove(this, kSC4MessageViewTChange3);
                if (cIGZUnknown* t = m74.p) {
                    m74.p = 0;
                    t->Release();
                }
                break;
            }
            if (p) p->Release();
            return true;
        }
    }
    return false;
}
#pragma code_seg()




