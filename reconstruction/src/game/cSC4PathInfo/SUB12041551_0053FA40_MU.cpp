//@@block 0053FA40
#include <hash_map>
#include <vector>
struct cRZRandom_0053FA40 { unsigned RandomUint32UniformMax(unsigned); };
struct PathRec_0053FA40 { char pad_0xad[0xc]; unsigned mC; };
struct cSC4PathInfo_0053FA40 {
    char pad_0xad[0x1b];
    std::hash_map<unsigned long, PathRec_0053FA40> paths;
    PathRec_0053FA40* GetRandomPath(int a, unsigned char b, unsigned char c, cRZRandom_0053FA40* rng, unsigned* out);
};
#pragma code_seg(".text$0053FA40")
PathRec_0053FA40* cSC4PathInfo_0053FA40::GetRandomPath(int a, unsigned char b, unsigned char c, cRZRandom_0053FA40* rng, unsigned* out)
{
    PathRec_0053FA40* result = 0;
    std::vector<unsigned long> v;
    unsigned n = 0;
    unsigned key = (((a << 16) | b) << 8) | c;
    std::hash_map<unsigned long, PathRec_0053FA40>::iterator it;
    for (it = paths.begin(); it != paths.end(); ++it)
    {
        if (((*it).first & 0xff00ffff) == key)
        {
            ++n;
            v.push_back((unsigned long)&(*it).second);
        }
    }
    if (n > 0)
    {
        result = (PathRec_0053FA40*)v[rng->RandomUint32UniformMax(n)];
        if (out)
        {
            *out = result->mC;
        }
    }
    return result;
}
#pragma code_seg()
// submitted: pilot2-d; model claude-opus-5-5
