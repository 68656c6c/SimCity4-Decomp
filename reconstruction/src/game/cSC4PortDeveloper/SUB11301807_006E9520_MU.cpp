#include <list>
//@@block 006E9520
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Lot6E_006E9520 { V16 V4 V1 virtual void f21(int *, int *); };
struct It6E_006E9520 { char pad_0xad[0x14]; float f14; Lot6E_006E9520 *GetLot(); };
struct cSC4PortDeveloper_006E9520 {
    char pad_0xad[0x44];
    std::list<It6E_006E9520 *> l;
    bool GetLeastEfficientPort(float *out, int *p);
};
#pragma code_seg(".text$006E9520")
bool cSC4PortDeveloper_006E9520::GetLeastEfficientPort(float *out, int *p)
{
    bool r = false;
    if (l.begin() != l.end())
    {
        std::list<It6E_006E9520 *>::iterator it = l.begin();
        It6E_006E9520 *best = *it;
        int init = *(int *)&best->f14;
        float bv; *(int *)&bv = init;
        for (++it; it != l.end();)
        {
            float v = (*it)->f14;
            if (*(float *)&v < *(float *)&bv)
                *(int *)&bv = *(int *)&v;
        }
        best->GetLot()->f21(p, p + 1);
        *(int *)out = *(int *)&bv;
        r = true;
    }
    return r;
}
#pragma code_seg()
// submitted: wave1-b; model claude-opus-5-5
