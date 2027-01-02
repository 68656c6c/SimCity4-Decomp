#include "SC4MessageIDs.h"
extern "C" double pow(double, double);
#pragma intrinsic(pow)
struct ZR_007CDC50 { int zoom; int rot; };
struct IMsg2_007CDC50 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void SetVoid1(void *p);
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual void SetVoid2(void *p);
};
struct MsgMem_007CDC50 { IMsg2_007CDC50 *Ctor(); };
struct IMsgServ_007CDC50 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Send(IMsg2_007CDC50 *m); };
struct IFW_007CDC50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSysServ(unsigned a, unsigned b, void **p); };
IFW_007CDC50 *FUN_008793ec_007CDC50();
void *__cdecl FUN_009133da_007CDC50(unsigned n);
struct SvcPtr_007CDC50 {
    IMsgServ_007CDC50 *p; void Dtor();
    __forceinline SvcPtr_007CDC50() : p(0) {
        IFW_007CDC50 *fw = FUN_008793ec_007CDC50();
        if (fw) fw->GetSysServ(0x4fa845b, 0x652294c7, (void **)&p);
    }
};
struct Cam_007CDC50;
struct ViewUtil_007CDC50 { void UpdateCameraPosition(Cam_007CDC50 *c); };
extern ViewUtil_007CDC50 *DAT_00b43dd8_007CDC50;
struct Cam_007CDC50 {
    char pad_u1[0xc]; int i0c; char pad_0x10[0xf0 - 0x10]; float f0, f4, f8, fc; ZR_007CDC50 z100, z108, z110;
    void SetCustomMagnification_007CDC50(float m);
    void SendPreViewChangeMessage_007CDC50(int a);
    void UpdateCameraZoomAndRotationParams_007CDC50();
    void UpdateCameraPositionParams_007CDC50();
    void UpdateScrollBounds_007CDC50();
    void ClampTargetToScrollBounds_007CDC50();
    bool SetZoom(float z);
};
#pragma code_seg(".text$007CDC50")
bool Cam_007CDC50::SetZoom(float z)
{
    float mag = 1.0f;
    if (z >= f4 && z <= fc && z > f8) {
        double nc1 = pow(2.0, z - f8);
        float m2 = (float)nc1;
        z = f8;
        mag = m2;
    }
    if (z >= f4 && z <= f8) {
        if (z != (float)z108.zoom || mag != f0) {
            SetCustomMagnification_007CDC50(mag);
            z100 = z108;
            z108.zoom = (int)z;
            z110 = z108;
            if (i0c) {
            SendPreViewChangeMessage_007CDC50(2);
            UpdateCameraZoomAndRotationParams_007CDC50();
            UpdateCameraPositionParams_007CDC50();
            if (DAT_00b43dd8_007CDC50) {
                DAT_00b43dd8_007CDC50->UpdateCameraPosition(this);
                UpdateScrollBounds_007CDC50();
            }
            SvcPtr_007CDC50 svc;
            MsgMem_007CDC50 *mem = (MsgMem_007CDC50 *)FUN_009133da_007CDC50(0x2c);
            IMsg2_007CDC50 *m = mem ? mem->Ctor() : 0;
            if (m) m->AddRef();
            m->SetType(kSC4MessageCameraUpdated);
            m->SetVoid1(this);
            svc.p->Send(m);
            m->SetType(kSC4MessageViewZRChange2);
            m->SetVoid1(&z100);
            m->SetVoid2(&z110);
            svc.p->Send(m);
            m->SetType(kSC4MessageViewZRChange3);
            svc.p->Send(m);
            m->Release();
            svc.Dtor();
            ClampTargetToScrollBounds_007CDC50();
            return true;
            }
            return false;
        }
    }
    return false;
}
#pragma code_seg()












