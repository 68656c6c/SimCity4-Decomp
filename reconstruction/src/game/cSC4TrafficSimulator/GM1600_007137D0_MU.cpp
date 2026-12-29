//@@block 007137D0
#include <hash_map>
struct J_Val_007137D0 { unsigned short d[16]; unsigned short total; unsigned short s[16]; };
typedef std::hash_map<unsigned long, J_Val_007137D0> J_M_007137D0;
struct J_This_007137D0 { char pad_0xad[0x178]; J_M_007137D0 tbl; bool Fn(int); };
#pragma code_seg(".text$007137D0")
bool J_This_007137D0::Fn(int)
{
    J_M_007137D0::iterator it;
    for (it = tbl.begin(); it != tbl.end(); ++it)
    {
        J_Val_007137D0* n = &(*it).second;
        unsigned sum = 0;
        for (int i = 0; i < 16; i++)
        {
            n->d[i] = n->s[i];
            sum += n->s[i];
        }
        if (sum > 0xffff)
            sum = 0xffff;
        n->total = (unsigned short)sum;
    }
    return true;
}
#pragma code_seg()

