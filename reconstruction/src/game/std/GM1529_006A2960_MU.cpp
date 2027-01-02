#include <map>

class cISC4Demand;
struct C6A_006A2960 {
    virtual void v0_006A2960(); virtual void v1_006A2960(); virtual void v2_006A2960(); virtual void Init();
    char pad_0x4[0xd - 4]; bool inited; char pad_0xe[0x50 - 0xe]; std::map<unsigned, cISC4Demand*> demands;
    cISC4Demand* GetDemand(unsigned a, unsigned b);
};
#pragma code_seg(".text$006A2960")
cISC4Demand* C6A_006A2960::GetDemand(unsigned a, unsigned b)
{
    if (!inited)
        Init();
    std::map<unsigned, cISC4Demand*>::iterator it = demands.find(a + b);
    if (it != demands.end())
        return it->second;
    return 0;
}
#pragma code_seg()
