#include <vector>
#include "cIGZIStream.h"
struct cIGZUnknownF_00471A70 { virtual void v0_00471A70(); virtual void AddRef(); virtual void Release(); };
bool __cdecl SC4ReadGZSerializable_00471A70(cIGZIStream &, unsigned long, cIGZUnknownF_00471A70 **, int);
struct cSC4Flame_00471A70 {
    char d[0x50];
    cSC4Flame_00471A70();
    bool Read(cIGZIStream &);
    void *operator new(unsigned n) { return ::operator new(n); }
};
struct cSC4Occupant_00471A70 {
    char d[0x38];
    bool Read(cIGZIStream &);
};
struct cSC4FireOccupant_00471A70 : cSC4Occupant_00471A70 {
    unsigned long m38, m3c, m40;
    int m44, m48;
    cIGZUnknownF_00471A70 *m4c;
    std::vector<cSC4Flame_00471A70 *> flames;
    bool Read(cIGZIStream &s);
};
#pragma code_seg(".text$00471A70")
bool cSC4FireOccupant_00471A70::Read(cIGZIStream &s)
{
    unsigned short ver;
    s.GetUint16(ver);
    if (ver != 3)
        return false;
    if (cSC4Occupant_00471A70::Read(s))
    {
        s.GetUint32(reinterpret_cast<uint32_t &>(m38));
        s.GetUint32(reinterpret_cast<uint32_t &>(m3c));
        s.GetUint32(reinterpret_cast<uint32_t &>(m40));
        if (m4c)
        {
            cIGZUnknownF_00471A70 *p = m4c;
            m4c = 0;
            p->Release();
        }
        SC4ReadGZSerializable_00471A70(s, 0x26bb767e, &m4c, 0);
        unsigned long count;
        s.GetUint32(reinterpret_cast<uint32_t &>(count));
        for (unsigned long i = 0; i < count; i++)
        {
            cSC4Flame_00471A70 *f = new cSC4Flame_00471A70;
            if (!f->Read(s))
                return false;
            flames.push_back(f);
        }
    }
    return !s.GetError();
}
#pragma code_seg()



