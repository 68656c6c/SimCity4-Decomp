#include <list>
struct Lot6E_006E9520 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void f21(int *, int *); };
struct It6E_006E9520 { char unknown_0x00[0x14]; float f14; Lot6E_006E9520 *GetLot(); };
struct cSC4PortDeveloper_006E9520 {
    char unknown_0x00[0x44];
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
