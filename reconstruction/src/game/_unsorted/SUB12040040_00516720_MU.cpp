#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct Obj516_00516720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3* p); };
struct P516_00516720 { V16 V16 V16 virtual Obj516_00516720* Get(); };
struct It516_00516720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual unsigned TypeId();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Active();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual bool GetInfo(cS3DVector3* a, int* b); float Strength(void* a, int b); };
struct LN516_00516720 { LN516_00516720* next; LN516_00516720* prev; It516_00516720* val; };
struct Grid516_00516720 { char unknown_0x00[0x18]; LN516_00516720** GetTract(float x, float z); };
extern float g_b227cc_00516720;
extern const float g_zero_a81054_00516720;
struct Sc516_00516720 { char unknown_0x00[0x1c]; Grid516_00516720 grid; char f34[0x21]; char f55; float GetCompositeAttractionCommotion(P516_00516720* p); };
#pragma code_seg(".text$00516720")
float Sc516_00516720::GetCompositeAttractionCommotion(P516_00516720* p)
{
    if (f55 != 0 && p != 0)
    {
        float sum = 0.0f;
        cS3DVector3 pos(g_b227cc_00516720, g_b227cc_00516720, g_b227cc_00516720);
        p->Get()->GetPos(&pos);
        pos.y = 0.0f;
        LN516_00516720** lst = grid.GetTract(pos.x, pos.z);
        
        for (LN516_00516720* n = (*lst)->next; n != *lst; n = n->next)
        {
            It516_00516720* o = n->val;
            int s;
            if (o->Active() && o->TypeId() == 0x6a1628ba && o->GetInfo(&pos, &s))
                sum += (float)fabs(o->Strength(f34, s));
        }
        return sum;
    }
    return g_zero_a81054_00516720;
}
