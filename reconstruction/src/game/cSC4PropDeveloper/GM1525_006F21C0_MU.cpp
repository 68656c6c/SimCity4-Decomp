#include <vector>
struct O_6F21C0_006F21C0 { virtual void vfn_0x0(); virtual void AddRef(); };
struct S_6F21C0_006F21C0 {
    char unknown_0x00[0xa04];
    std::vector<O_6F21C0_006F21C0 *> v;
    void AddPropRequester(O_6F21C0_006F21C0 *o);
};
#pragma code_seg(".text$006F21C0")
void S_6F21C0_006F21C0::AddPropRequester(O_6F21C0_006F21C0 *o)
{
    o->AddRef();
    v.push_back(o);
}
#pragma code_seg()


