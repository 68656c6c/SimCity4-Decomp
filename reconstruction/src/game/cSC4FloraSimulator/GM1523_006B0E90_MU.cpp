#include <vector>
//@@block 006B0E90
extern std::vector<unsigned long> g412b_006B0E90;
#pragma code_seg(".text$006B0E90")
void __stdcall F412b_006B0E90(std::vector<unsigned long> *v) {
    v->clear();
    std::vector<unsigned long>::const_iterator it = g412b_006B0E90.begin();
    std::vector<unsigned long>::const_iterator end = g412b_006B0E90.end();
    for (; it != end; ++it) {
        unsigned long x = *it;
        v->push_back(x);
    }
}
#pragma code_seg()



