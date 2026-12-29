//@@block 0053EAA0
#include <hash_set>
union K53_0053EAA0 { unsigned long v; struct { unsigned lo : 16; unsigned mid : 8; unsigned hi : 8; } b; };
struct cSC4PathInfo_0053EAA0 {
    char pad_u1[0x1c];
    std::hash_set<unsigned long> m;
    int GetLaneCount(int, unsigned char, unsigned char);
};
#pragma code_seg(".text$0053EAA0")
int cSC4PathInfo_0053EAA0::GetLaneCount(int a, unsigned char b, unsigned char c)
{
    int key = ((a << 16 | b) << 8) | c;
    int n = 0;
    typedef std::hash_set<unsigned long>::iterator It53_0053EAA0;
    It53_0053EAA0 it; for (it = m.begin(); it != m.end(); ++it) {
        K53_0053EAA0 k; k.v = *it;
        if ((k.v & 0xff00ffff) == key)
            ++n;
    }
    return n;
}
#pragma code_seg()

