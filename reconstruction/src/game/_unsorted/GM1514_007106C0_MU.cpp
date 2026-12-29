//@@block 007106C0
#include <vector>
char FUN_005ff510_007106C0(void*, unsigned, void*);
struct PP_7106_007106C0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void* vfn_0xc(); };
struct E_7106_007106C0 { int a[3]; unsigned v[4]; };
struct cSC4TrafficSimulator_007106C0 { char p[0x70]; std::vector<E_7106_007106C0> items; unsigned GetConnectedDestinationCount(PP_7106_007106C0* p, int k); };
#pragma code_seg(".text$007106C0")
unsigned cSC4TrafficSimulator_007106C0::GetConnectedDestinationCount(PP_7106_007106C0* p, int k)
{
    if (k > 3)
        return 0;
    std::vector<unsigned long> ids;
    if (!FUN_005ff510_007106C0(p->vfn_0xc(), 0x2a4f9c74, &ids))
        return 0;
    unsigned best = 0;
    int n = ids.size();
    for (int i = 0; i < n; i++)
    {
        unsigned idx = ids[i];
        if (idx < (unsigned)items.size())
        {
            if (items[idx].v[k] > best)
                best = items[idx].v[k];
        }
    }
    return best;
}
#pragma code_seg()




