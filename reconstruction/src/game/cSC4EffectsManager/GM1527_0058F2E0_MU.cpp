//@@block 0058F2E0
#include <hash_map>
struct Key58_0058F2E0 { unsigned a, b; };
struct HashK58_0058F2E0 { size_t operator()(const Key58_0058F2E0 &k) const { return k.b ^ k.a; } };
struct EqK58_0058F2E0 { bool operator()(const Key58_0058F2E0 &x, const Key58_0058F2E0 &y) const { return x.a == y.a && x.b == y.b; } };
typedef std::hash_multimap<Key58_0058F2E0, int, HashK58_0058F2E0, EqK58_0058F2E0> Tab58_0058F2E0;
struct Desc58_0058F2E0 { int a; unsigned v; char pad_0xad[0x30]; };
struct Em58_0058F2E0 {
    char pad_0xad[0xac]; Desc58_0058F2E0* descs; char pad_0xb0[0xb90 - 0xb0]; unsigned lim; char pad_0xb94[0xd00 - 0xb94]; Tab58_0058F2E0 tab;
    int FindEffectDesc(Key58_0058F2E0 k);
};
#pragma code_seg(".text$0058F2E0")
int Em58_0058F2E0::FindEffectDesc(Key58_0058F2E0 k)
{
    std::pair<Tab58_0058F2E0::iterator, Tab58_0058F2E0::iterator> r = tab.equal_range(k);
    int best = 0;
    int res = -1;
    for (Tab58_0058F2E0::iterator it = r.first; it != r.second; ++it) {
        int idx = (*it).second;
        unsigned v = descs[idx].v;
        if (v <= lim && (int)v > best) { res = idx; best = v; }
    }
    return res;
}
#pragma code_seg()



