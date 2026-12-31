#include <map>
#include <vector>
#include <list>
#include "cIGZOStream.h"
#include "cSC4TripData.h"
char __cdecl FUN_005d99a0_006C0080(cIGZOStream *, int);
struct G696C_006C0080 { virtual void v0_006C0080(); virtual void v1_006C0080(); virtual void v2_006C0080(); virtual int fc(); };
typedef std::map<int, unsigned short> G696M_006C0080;
struct G696PH_006C0080 { char Write_005FD990(cIGZOStream *); char a[0x18]; };
struct G696Lot_006C0080 {
    char pad_u1[4]; G696PH_006C0080 m4;
    unsigned char m1c, m1d, m1e, m1f; float m20, m24, m28; char pad_0x2c[4]; G696C_006C0080 *m30; int m34, m38; char pad_0x3c[0xc];
    int m48, m4c; std::vector<G696M_006C0080> m50; G696M_006C0080 m5c;
    float m68, m6c, m70; char p74;
    unsigned char m75, m76, m77, m78, m79, m7a, m7b, m7c, m7d, m7e, m7f;
    std::list<cSC4TripData> m80; unsigned char m84;
    char Write(cIGZOStream *s);
};
#pragma code_seg(".text$006C0080")
char G696Lot_006C0080::Write(cIGZOStream *s)
{
    s->SetUint16(8);
    G696C_006C0080 *c = m30;
    s->SetUint32(c ? c->fc() : 0);
    s->SetUint8(m75);
    s->SetUint8(m1c);
    s->SetUint8(m1d);
    s->SetUint8(m1e);
    s->SetUint8(m1f);
    s->SetUint8(m76);
    s->SetUint8(m77);
    s->SetFloat32(m20);
    s->SetFloat32(m28);
    s->SetFloat32(m24);
    s->SetUint8(m78);
    s->SetUint8(m79);
    s->SetUint8(m7a);
    s->SetUint8(m7b);
    s->SetUint8(m7c);
    s->SetUint8(m7d);
    s->SetUint8(m7e);
    s->SetUint32(m34);
    s->SetUint32(m38);
    s->SetUint8(m7f);
    FUN_005d99a0_006C0080(s, m48);
    FUN_005d99a0_006C0080(s, m4c);
    s->SetUint8((unsigned char)m50.size());
    for (std::vector<G696M_006C0080>::iterator e = m50.begin(); e != m50.end(); ++e)
    {
        s->SetUint8((unsigned char)(*e).size());
        for (G696M_006C0080::iterator n = (*e).begin(); n != (*e).end(); ++n)
        {
            int k = (*n).first;
            unsigned short w = (*n).second;
            s->SetUint32(k);
            s->SetUint16(w);
        }
    }
    s->SetUint8((unsigned char)m5c.size());
    for (G696M_006C0080::iterator n = m5c.begin(); n != m5c.end(); ++n)
    {
        int k = (*n).first;
        unsigned short w = (*n).second;
        s->SetUint32(k);
        s->SetUint16(w);
    }
    s->SetFloat32(m68);
    s->SetFloat32(m6c);
    s->SetFloat32(m70);
    m4.Write_005FD990(s);
    s->SetUint32(m80.size());
    for (std::list<cSC4TripData>::iterator q = m80.begin(), qe = m80.end(); q != qe; ++q)
    {
        if (!(*q).Write(*s))
            return 0;
    }
    s->SetUint8(m84);
    return s->GetError() == 0;
}
#pragma code_seg()
