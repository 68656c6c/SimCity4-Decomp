#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#endif
struct A14Vec_004C9310 { unsigned* first; unsigned* last; unsigned* end; };
struct A14Cost_004C9310 { int pad[4]; __int64 v; int pad2; float z; };
struct A14Occ_004C9310 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void* AsPH(); };
struct A14Costs_004C9310 { V16 V16 V16 V1 V1 V1 virtual bool GetCost(void* ph, unsigned id, A14Cost_004C9310* out); };
extern A14Costs_004C9310* A14_g_b43d64_004C9310;
bool __cdecl A14_GetPropertyValue_004C9310(void* ph, unsigned id, A14Vec_004C9310* v);
bool __cdecl A14_SetStaticControlSimoleons_004C9310(int a, int b, __int64 v);
void __cdecl A14_free_004C9310(void* p);
#pragma code_seg(".text$004C9310")
bool __cdecl A14_SetOrGetOccupantCost_004C9310(int a1, int a2, bool flag, A14Occ_004C9310* occ)
{
    if (flag)
    {
        A14Cost_004C9310 cost;
        cost.z = 0;
        A14Vec_004C9310 v;
        v.first = 0;
        v.last = 0;
        v.end = 0;
        if (A14_GetPropertyValue_004C9310((occ->AsPH()), 0xea54d285, &v))
        {
            __int64 total = 0;
            for (unsigned i = 0; i < (unsigned)(v.last - v.first); i++)
            {
                A14Costs_004C9310* c_21 = A14_g_b43d64_004C9310;
                if (c_21->GetCost(occ->AsPH(), v.first[i], &cost))
                {
                    total += cost.v;
                }
            }
            flag = (bool)(A14_SetStaticControlSimoleons_004C9310(a1, a2, total));
            if (v.first)
            {
                A14_free_004C9310(v.first);
            }
            return flag;
        }
        if (v.first)
        {
            A14_free_004C9310(v.first);
        }
        return false;
    }
    return true;
}
#pragma code_seg()

