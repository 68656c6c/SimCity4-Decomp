#include "cS3DVector3.h"
struct Occ4E8 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void *Props(); virtual void vfn_0x1c(); virtual void Pos(cS3DVector3 *); };
struct Msg4E8 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Send(unsigned, int, int, int, int); };
extern float DAT_00b21974;
char __cdecl FUN_005fd480(void *, unsigned, int *);
struct C4E8 { char unknown_0x00[0x20]; Msg4E8 *m; void F(Occ4E8 *o, char flag); };
#pragma code_seg(".text$004E8720")
void C4E8::F(Occ4E8 *o, char flag)
{
    if (!o || !m)
    {
        return;
    }
    void *pr = o->Props();
    if (!pr)
    {
        return;
    }
    int v = 0;
    if (!FUN_005fd480(pr, 0x6a36afac, &v))
    {
        return;
    }
    if (!flag)
    {
        m->Send(0x6a451908, v + (int)o, 0, 0, 0);
        return;
    }
    cS3DVector3 pos;
    pos.x = DAT_00b21974;
    pos.y = DAT_00b21974;
    pos.z = DAT_00b21974;
    o->Pos(&pos);
    m->Send(0xea451903, v, v + (int)o, 1, 0);
    m->Send(0xca45190f, v + (int)o, (int)pos.x, (int)pos.y, (int)pos.z);
}
#pragma code_seg()
