//@@block 0053E550
#include <hash_set>
struct cSC4PathInfo_0053E550 { char pad_0xad[0x1c]; std::hash_set<unsigned long> set; int GetStopPointCount(unsigned a, unsigned char b, unsigned char c, unsigned char d); };
#pragma code_seg(".text$0053E550")
int cSC4PathInfo_0053E550::GetStopPointCount(unsigned a, unsigned char b, unsigned char c, unsigned char d)
{
    int n = 0;
    unsigned m3 = 0;
    if (a == 0)
    {
        m3 = 0xf000000;
    }
    if (b == 0xff)
    {
        m3 |= 0xff00;
    }
    if (0xff == c)
    {
        m3 |= 0xff;
    }
    if (d == 0xff)
    {
        m3 |= 0xff0000;
    }
    unsigned key = ((((a | 0x10) << 8 | d) << 8 | b) << 8) | c;
    std::hash_set<unsigned long>::iterator it;
    for (it = set.begin(); it != set.end(); ++it)
    {
        unsigned k = *it;
        unsigned m = 0;
        if ((unsigned char)(k >> 8) == 0xff)
        {
            m = 0xff00;
        }
        if ((unsigned char)k == 0xff)
        {
            m |= 0xff;
        }
        if ((m | k | m3) == (m | key | m3))
        {
            n++;
        }
    }
    return n;
}
#pragma code_seg()

