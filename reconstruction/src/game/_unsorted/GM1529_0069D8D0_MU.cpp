#include <hash_map>
struct V69_0069D8D0 { int v; };
struct S69_0069D8D0 { char unknown_0x00[0x2c]; std::hash_map<unsigned long, V69_0069D8D0> m; const V69_0069D8D0* GetConditionalBuildingStatus(unsigned long k); };
#pragma code_seg(".text$0069D8D0")
const V69_0069D8D0* S69_0069D8D0::GetConditionalBuildingStatus(unsigned long k)
{
    std::hash_map<unsigned long, V69_0069D8D0>::const_iterator it = m.find(k);
    if (it != m.end())
        return &(*it).second;
    return 0;
}
#pragma code_seg()

