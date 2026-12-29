//@@block 00711590
#include <hash_set>
struct H711_00711590 { size_t operator()(unsigned short v) const { return v; } };
struct Rand711_00711590 { double RandomDoubleUniform(); };
class cSC4TrafficSimulator711_00711590 {
public:
    char pad_0xad0[0x6fa];
    Rand711_00711590 *rnd;
    char pad_0x700[0x800 - 0x700];
    std::hash_multiset<unsigned short, H711_00711590> rail;
    char pad_0x814[0xd04 - 0x814];
    float accidentProb;
    bool CheckRailAccident(unsigned char x, unsigned z);
};
#pragma code_seg(".text$00711590")
bool cSC4TrafficSimulator711_00711590::CheckRailAccident(unsigned char x, unsigned z)
{
    if (rail.count((unsigned short)((x << 8) | z)) == 0)
        return false;
    return rnd->RandomDoubleUniform() < accidentProb;
}
#pragma code_seg()
