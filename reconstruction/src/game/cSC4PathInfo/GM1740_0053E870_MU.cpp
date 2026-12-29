//@@block 0053E870
#include <hash_set>
#include <vector>
struct G991_PI_0053E870_0053E870 { char pad_0xad[0x1c]; std::hash_set<unsigned long> set; unsigned GetPathsFromEntryEdge(unsigned, char, std::vector<unsigned long>&); };
#pragma code_seg(".text$0053E870")
unsigned G991_PI_0053E870_0053E870::GetPathsFromEntryEdge(unsigned edge, char v, std::vector<unsigned long>& out)
{
    int count = 0;
    out.clear();
    std::hash_set<unsigned long>::iterator it;
    for (it = set.begin(); it != set.end(); ++it)
    {
        unsigned long k = *it;
        if ((k & 0xf0000000) == 0)
        {
            if (((k >> 24) & 0xf) == edge && (char)(k >> 8) == v)
            {
                out.push_back(k);
                ++count;
            }
        }
    }
    return count;
}
#pragma code_seg()

