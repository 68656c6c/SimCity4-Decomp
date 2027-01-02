#include "SC4MessageIDs.h"
typedef unsigned int uint;
struct Msg_007CD540 {
    virtual void vfn_0x00(); virtual void add(); virtual void rel(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void type(uint);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void d1(void *);
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual void d2(void *);
    Msg_007CD540 *FUN_009134d6();
};
struct Disp_007CD540 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void send(Msg_007CD540 *); };
struct SvcPtr_007CD540 { Disp_007CD540 *p; void FUN_004495c0(); };
struct Svc_007CD540 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void get(uint, uint, void *); };
struct Vw_007CD540 { void FUN_007f83f0(void *); };
Svc_007CD540 *__cdecl FUN_008793ec_007CD540();
void *__cdecl FUN_009133da_007CD540(uint);
extern Vw_007CD540 *DAT_00b43dd8_007CD540;
struct Pr_007CD540 { int a, b; };
struct Cam_007CD540 {
    char a[0xc]; int m0c; char b[0x100 - 0x10]; Pr_007CD540 m100; Pr_007CD540 m108; Pr_007CD540 m110;
    void SendPreViewChangeMessage_007CC000_007CD540(int); void FUN_007cbe40_007CD540(); void FUN_007cc290_007CD540(); void FUN_007ccc60_007CD540(); void FUN_007cd000_007CD540();
    char F(int n);
};
#pragma code_seg(".text$007CD540")
char Cam_007CD540::F(int n)
{
    if (n >= 0 && n <= 3 && n != m108.b)
    {
        m100 = m108;
        m108.b = n;
        m110 = m108;
        if (m0c)
        {
            SendPreViewChangeMessage_007CC000_007CD540(2);
            FUN_007cbe40_007CD540();
            FUN_007cc290_007CD540();
            if (DAT_00b43dd8_007CD540)
            {
                DAT_00b43dd8_007CD540->FUN_007f83f0(this);
                FUN_007ccc60_007CD540();
            }
            SvcPtr_007CD540 s;
            s.p = 0;
            Svc_007CD540 *svc = FUN_008793ec_007CD540();
            if (svc)
                svc->get(0x4fa845b, 0x652294c7, &s);
            void *mem = FUN_009133da_007CD540(0x2c);
            Msg_007CD540 *msg = mem ? ((Msg_007CD540 *)mem)->FUN_009134d6() : 0;
            if (mem && msg)
                msg->add();
            msg->type(kSC4MessageCameraUpdated);
            msg->d1(this);
            s.p->send(msg);
            msg->type(kSC4MessageViewZRChange2);
            msg->d1(&m100);
            msg->d2(&m110);
            s.p->send(msg);
            msg->type(kSC4MessageViewZRChange3);
            s.p->send(msg);
            msg->rel();
            s.FUN_004495c0();
            FUN_007cd000_007CD540();
            return 1;
        }
        return 0;
    }
    return 1;
}
#pragma code_seg()
