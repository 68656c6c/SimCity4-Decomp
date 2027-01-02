#include <hash_map>
struct G260M_0065EB00 { char unknown_0x00[0x14]; std::hash_map<unsigned, int> m; bool GetHeight(unsigned k, int *out); };
#pragma code_seg(".text$0065EB00")
bool G260M_0065EB00::GetHeight(unsigned k, int *out)
{
    std::hash_map<unsigned, int>::iterator it = m.find(k);
    if (it != m.end()) { *out = it->second; return true; }
    return false;
}
#pragma code_seg()
