//@@block 00448170
#include <hash_set>
struct G120H_00448170_00448170 { size_t operator()(unsigned k) const { return k >> 2; } };
typedef std::hash_set<unsigned, G120H_00448170_00448170> G120S_00448170_00448170;
struct G120I_00448170_00448170 { void *n; void *t; };
struct G120T_00448170_00448170 {
    int f0;
    void **b, **e;
    int f0c, f10;
    void Find_00448130(G120I_00448170_00448170 *out, const unsigned *key);
};
struct G120_00448170_00448170 {
    char pad_0xad[0xc8];
    G120S_00448170_00448170 t[4];
    char FindTickableObject(unsigned key, unsigned type);
};
#pragma code_seg(".text$00448170")
char G120_00448170_00448170::FindTickableObject(unsigned key, unsigned type)
{
    if (type == (unsigned)-1)
    {
        G120S_00448170_00448170 *p = &t[3];
        for (int i = 3; i >= 0; --i, --p)
        {
            if (p->find(key) != p->end())
                goto yes;
        }
        goto no;
    }
    int k;
    if (type >= 0xc0)
        k = 0;
    else if (type >= 0x80)
        k = 1;
    else
        k = (type < 0x40) + 2;
    G120I_00448170_00448170 r;
    ((G120T_00448170_00448170 *)&t[k])->Find_00448130(&r, &key);
    if (r.n)
        goto yes;
no:
    return false;
yes:
    return true;
}
#pragma code_seg()

