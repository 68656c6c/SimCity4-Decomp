#include "cS3DVector3.h"
#include "SC4MessageIDs.h"
#pragma intrinsic(sqrt)
struct Occ_J_00544F30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void GetPos(cS3DVector3* p); virtual void GetPos2(cS3DVector3* p);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual char HasFlag(int f);
    char HandleCrowd(cS3DVector3* p, int ev);
};
struct Node_J_00544F30 { Node_J_00544F30* next; Node_J_00544F30* prev; Occ_J_00544F30* val; };
struct Msg_J_00544F30 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned id);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetA(int a);
        virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
        virtual void SetB(int b);
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
        virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
        virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
        virtual void SetObj(void* o);
    Msg_J_00544F30* Ctor();
};
struct Disp_J_00544F30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual char Send(Msg_J_00544F30* m, int f); };
extern Disp_J_00544F30* DAT_00b43ccc_00544F30;
extern float DAT_00b228dc_00544F30;
void* __cdecl FUN_009133da_00544F30(unsigned n);
struct Mgr_J_00544F30 { char unknown_0x00[0x44]; Node_J_00544F30* head; char F(Occ_J_00544F30* o, int ev, unsigned r); };
#pragma code_seg(".text$00544F30")
char Mgr_J_00544F30::F(Occ_J_00544F30* o, int ev, unsigned r)
{
    cS3DVector3 w;
    cS3DVector3 v;
    v.x = DAT_00b228dc_00544F30;
    v.y = DAT_00b228dc_00544F30;
    int count = 0;
    v.z = DAT_00b228dc_00544F30;
    w.x = DAT_00b228dc_00544F30;
    w.y = DAT_00b228dc_00544F30;
    w.z = DAT_00b228dc_00544F30;
    o->GetPos2(&v);
    for (Node_J_00544F30* n = head->next; n != head;)
    {
        Node_J_00544F30* c = n;
        n = n->next;
        Occ_J_00544F30* other = c->val;
        other->GetPos(&w);
        float dx = w.x - v.x, dy = w.y - v.y, dz = w.z - v.z;
        w.x = dx;
        w.y = dy;
        w.z = dz;
        if ((float)sqrt(dz * dz + dy * dy + dx * dx) < (float)r && !other->HasFlag(0x4000) && other->HandleCrowd(&v, ev))
        {
            count++;
        }
    }
    void* mem = FUN_009133da_00544F30(0x2c);
    Msg_J_00544F30* m;
    if (mem)
    {
        m = ((Msg_J_00544F30*)mem)->Ctor();
    }
    else
    {
        m = 0;
    }
    m->AddRef();
    m->SetType(kSC4MessageCrowdReactionResult);
    m->SetObj(o);
    m->SetA(ev);
    m->SetB(count);
    DAT_00b43ccc_00544F30->Send(m, 0);
    m->Release();
    return 1;
}
#pragma code_seg()
