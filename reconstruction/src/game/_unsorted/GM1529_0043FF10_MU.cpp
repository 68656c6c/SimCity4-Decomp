#include <vector>
struct S43_0043FF10 { char unknown_0x00[0xe0]; std::vector<unsigned long> v; bool HasButtonGUID(unsigned long x); };
#pragma code_seg(".text$0043FF10")
bool S43_0043FF10::HasButtonGUID(unsigned long x)
{
    for (unsigned i = 0; i < v.size(); i++)
        if (v[i] == x)
            return true;
    return false;
}
#pragma code_seg()


