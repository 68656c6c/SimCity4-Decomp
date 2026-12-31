#include "cS3DVector3.h"
struct Ob6F_006F1270 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* p); virtual void SetPos(cS3DVector3* p); };
struct It6F_006F1270 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Ob6F_006F1270* Get(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual unsigned Type(); };
struct Ter6F_006F1270 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float H13(float x, float z);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual float H30(float x, float z); };
struct Mgr6F_006F1270 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Upd(Ob6F_006F1270* o, int f); };
struct LN6F_006F1270 { LN6F_006F1270* next; LN6F_006F1270* prev; It6F_006F1270* val; };
extern Mgr6F_006F1270* g_b43d0c_006F1270;
extern Ter6F_006F1270* g_b43cf4_006F1270;
__forceinline float Abs6F_006F1270(float x) { int i = *(int*)&x & 0x7fffffff; return *(float*)&i; }
__forceinline const float& Max6F_006F1270(const float& a, const float& b) { return a < b ? b : a; }
struct PD6F_006F1270 { char unknown_0x00[0xa6c]; LN6F_006F1270* list; void UpdateSignpostHeights(int); };
#pragma code_seg(".text$006F1270")
void PD6F_006F1270::UpdateSignpostHeights(int)
{
    cS3DVector3 pos;
    LN6F_006F1270* head = list;
    Mgr6F_006F1270* c_2030 = g_b43d0c_006F1270;
    Ter6F_006F1270* ter = g_b43cf4_006F1270;
    for (LN6F_006F1270* n = head->next; n != head; n = n->next)
    {
        It6F_006F1270* it = n->val;
        if (it->Type() == 0xab72fbb3)
        {
            Ob6F_006F1270* o = it->Get();
            {
                o->GetPos(&pos);
                float h1 = ter->H30(pos.x, pos.z);
                float t = ter->H13(pos.x, pos.z);
                float m = Max6F_006F1270(t, h1);
                t = pos.y - m;

                if (Abs6F_006F1270(t) > 0.01f)
                {
                    pos.y = m;
                    o->SetPos(&pos);
                    c_2030->Upd(o, 1);
                }
            }
        }
    }
}
#pragma code_seg()


