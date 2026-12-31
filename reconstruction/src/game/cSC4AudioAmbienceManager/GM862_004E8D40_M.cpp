#include "cS3DVector3.h"
struct PH_4E8D40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool HasProp(unsigned id); };
struct Occ_4E8D40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual PH_4E8D40 *GetPH(); virtual void vfn_0x1c(); virtual void GetPos(cS3DVector3 *p); };
struct Snd_4E8D40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Post(unsigned id, Occ_4E8D40 *o, long x, long y, long z); };
bool __cdecl GetPropertyValue_005fd390(PH_4E8D40 *h, unsigned id, bool *v);
bool __cdecl GetPropertyValue_005fd480(PH_4E8D40 *h, unsigned id, int *v);
struct Amb_4E8D40 {
    char pad_u1[0x20];
    Snd_4E8D40 *snd;
    bool MoveSnd(Occ_4E8D40 *o);
    void HandleMoveOccupant(Occ_4E8D40 *o);
};
#pragma code_seg(".text$004E8D40")
void Amb_4E8D40::HandleMoveOccupant(Occ_4E8D40 *o)
{
    bool b;
    if (GetPropertyValue_005fd390(o->GetPH(), 0x29244db, &b) && b)
        return;
    PH_4E8D40 *h = o->GetPH();
    if (!h)
        return;
    if (h->HasProp(0x6a36afac) && snd)
    {
        cS3DVector3 p;
        o->GetPos(&p);
        snd->Post(0xca45190f, o, (long)p.x, (long)p.y, (long)p.z);
    }
    int v = 0;
    if (GetPropertyValue_005fd480(h, 0xca19d7ca, &v))
        MoveSnd(o);
}
#pragma code_seg()



