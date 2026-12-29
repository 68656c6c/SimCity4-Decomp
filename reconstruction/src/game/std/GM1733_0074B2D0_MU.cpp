//@@block 0074B2D0
#include <hash_set>
#include <vector>
struct Pt_74B_0074B2D0 { unsigned x, y; Pt_74B_0074B2D0(unsigned a, unsigned b) : x(a), y(b) {} Pt_74B_0074B2D0(const Pt_74B_0074B2D0 &o) : x(o.x), y(o.y) {} };
struct Sink_74B_0074B2D0 { virtual void v0_0074B2D0(); virtual void v1_0074B2D0(); virtual void v2_0074B2D0(); virtual void v3(); virtual void v4(); virtual void v5_0074B2D0(); virtual void v6_0074B2D0(); virtual void v7_0074B2D0();
    virtual void Set(std::vector<Pt_74B_0074B2D0> *v, int a, int b); };
struct Own_74B_0074B2D0 { char pad_0xad[0xc]; Sink_74B_0074B2D0 sink; };
struct Ter_74B_0074B2D0
{
    char pad_0xad[0x28];
    unsigned width;
    char pad_0x2c[0xe8 - 0x2c];
    Own_74B_0074B2D0 *own;
    void Highlight(std::hash_set<unsigned long> *h);
};
#pragma code_seg(".text$0074B2D0")
void Ter_74B_0074B2D0::Highlight(std::hash_set<unsigned long> *h)
{
    std::vector<Pt_74B_0074B2D0> v;
    if (own)
    {
        for (std::hash_set<unsigned long>::const_iterator it = h->begin(); it != h->end(); ++it)
            { unsigned k = *it; v.push_back(Pt_74B_0074B2D0(k % width, k / width)); }
        own->sink.Set(&v, 0, 1);
    }
}
#pragma code_seg()

