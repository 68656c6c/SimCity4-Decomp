//@@block 0053F000
#include <hash_map>
#include <vector>
struct JV_0053F000 { char pad_0xad[0x10]; unsigned char flags; };
struct cSC4PathInfo_0053F000 {
    char pad_0xad[0x1c]; std::hash_map<unsigned long, JV_0053F000> set;
    bool GetJunctionKeys(unsigned a, unsigned char b, std::vector<unsigned long> *out);
};
#pragma code_seg(".text$0053F000")
bool cSC4PathInfo_0053F000::GetJunctionKeys(unsigned a, unsigned char b, std::vector<unsigned long> *out)
{
    out->clear();
    typedef std::hash_map<unsigned long, JV_0053F000>::iterator It;
    It it;
    for (it = set.begin(); it != set.end(); ++it) {
        unsigned long k = (*it).first;
        if ((unsigned char)(k >> 8) == b && ((k >> 24) & 0xf) == a && ((*it).second.flags & 1))
            out->push_back(k);
    }
    return !out->empty();
}
#pragma code_seg()

