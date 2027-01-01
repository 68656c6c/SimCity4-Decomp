#include <vector>
#include "cIGZIStream.h"
#include "cISC4FireOccupant.h"
#include "cSC4Occupant.h"
struct cIGZUnknownF_00471A70 { virtual void v0_00471A70(); virtual void AddRef(); virtual void Release(); };
bool __cdecl SC4ReadGZSerializable_00471A70(cIGZIStream &, unsigned long, cIGZUnknownF_00471A70 **, int);
struct cSC4Flame_00471A70 {
    char d[0x50];
    cSC4Flame_00471A70();
    bool Read(cIGZIStream &);
    void *operator new(unsigned n) { return ::operator new(n); }
};
struct cSC4FireOccupant_00471A70 : cISC4FireOccupant, cSC4Occupant {
    unsigned long field_0x38, field_0x3c;
    unsigned long m40, m44, m48;
    int field_0x4c, field_0x50;
    cIGZUnknownF_00471A70 *occupant;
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
    if (cSC4Occupant::Read(s))
    {
        s.GetUint32(reinterpret_cast<uint32_t &>(m40));
        s.GetUint32(reinterpret_cast<uint32_t &>(m44));
        s.GetUint32(reinterpret_cast<uint32_t &>(m48));
        if (occupant)
        {
            cIGZUnknownF_00471A70 *p = occupant;
            occupant = 0;
            p->Release();
        }
        SC4ReadGZSerializable_00471A70(s, 0x26bb767e, &occupant, 0);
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



