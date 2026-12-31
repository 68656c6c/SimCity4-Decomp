#include "gzcom.h"
//@@block 004F1D60
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct IMsg_4f1 : cIGZUnknown { virtual void v3(); virtual unsigned GetType(); };
struct INotif_4f1 { V4 V1 virtual bool Add(void*, unsigned); virtual bool Remove(void*, unsigned); };
struct ARC_4f1 { cIGZUnknown* p; ARC_4f1& operator=(cIGZUnknown*); };
extern cIGZUnknown* DAT_00b43cb8;
char FUN_004f14b0();
struct L_4f1 {
    char pad_0xad[0x74]; ARC_4f1 m74; INotif_4f1* m78;
    void ReadTuning(); void CalcZoom();
    bool Handle(IMsg_4f1* msg);
};
#pragma code_seg(".text$004F1D60")
bool L_4f1::Handle(IMsg_4f1* msg)
{
    if (msg) {
        cIGZUnknown* p = 0;
        msg->QueryInterface(0x65297976, (void**)&p);
        if (p) {
            switch (msg->GetType()) {
            case 0x26d31ec1:
                m74 = DAT_00b43cb8;
                if (!m74.p) {
                    if (p) p->Release();
                    return false;
                }
                m78->Add(this, 0xa6b79602);
                m78->Add(this, 0xa6b79612);
                ReadTuning();
                CalcZoom();
                FUN_004f14b0();
                break;
            case 0x26d31ec2:
                m78->Remove(this, 0xa6b79602);
                m78->Remove(this, 0xa6b79612);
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




