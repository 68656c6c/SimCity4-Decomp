#include "cS3DVector3.h"
#include "SC4MessageIDs.h"
extern float g_f_00b21974_004E8990;
struct PH842_004E8990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void *Props(); };
struct Obj842_004E8990 { virtual bool QI(unsigned id, void *out); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual PH842_004E8990 *Holder(); virtual void vfn_0x18(); virtual void GetPos(cS3DVector3 *p); };
struct Data842_004E8990 { virtual bool QI(unsigned id, void *out); virtual void AddRef(); virtual void Release(); };
struct Msg842_004E8990 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual Data842_004E8990 *Data(); };
struct Sink842_004E8990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Post(unsigned id, float a, Obj842_004E8990 *b, int c, int d); };
struct Sink842b_004E8990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Post(unsigned id, Obj842_004E8990 *a, int b, int c, int d); };
char __cdecl FUN_005fd480_004E8990(void *, unsigned, float *);
struct cSC4AudioAmbienceManager_004E8990 { char unknown_0x00[0x20]; Sink842_004E8990 *m20; char _HandleRailwayCrossingMessage(Msg842_004E8990 *msg); };
#pragma code_seg(".text$004E8990")
char cSC4AudioAmbienceManager_004E8990::_HandleRailwayCrossingMessage(Msg842_004E8990 *msg)
{
    if (!m20)
        return 1;
    if (msg->Type() != kSC4MessageAutomatonApprochingIntersection)
        return 0;
    Obj842_004E8990 *q = 0;
    Data842_004E8990 *d = msg->Data();
    if (d)
        d->AddRef();
    if (q) { Obj842_004E8990 *t = q; q = 0; t->Release(); }
    if (d->QI(0xa9b40f05, &q))
    {
        float val;
        void *pr = q->Holder()->Props();
        if (FUN_005fd480_004E8990(pr, 0xaa87817a, &val))
        {
            cS3DVector3 pos(g_f_00b21974_004E8990, g_f_00b21974_004E8990, g_f_00b21974_004E8990);
            q->GetPos(&pos);
            m20->Post(0xea451903, val, q, 1, 0);
            ((Sink842b_004E8990*)m20)->Post(0xca45190f, q, (int)pos.x, (int)pos.y, (int)pos.z);
        }
    }
    d->Release();
    if (q)
        q->Release();
    return 1;
}
#pragma code_seg()
