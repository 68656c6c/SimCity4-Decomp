//@@block 006608C0
#include <string.h>
#include <string>
#include <list>
#include <map>
#include <hash_map>
#include "cRZString.h"
typedef unsigned int uint32_t;

struct cISC4Grid_006608C0
{
    virtual void v00_006608C0(); virtual void v04_006608C0(); virtual void v08_006608C0(); virtual void v0c_006608C0(); virtual void v10_006608C0(); virtual void v14_006608C0(); virtual void v18_006608C0(); virtual void v1c_006608C0();
    virtual void v20_006608C0(); virtual void v24_006608C0();
    virtual void GetCell(unsigned key, int *x, int *z);
};
extern cISC4Grid_006608C0 *gGrid_006608C0;
struct Group_006608C0
{
    std::map<unsigned, int> cells;
};
struct Self
{
    char pad_0xad[0x28];
    std::hash_map<unsigned, int> lookup;
    std::list<Group_006608C0 *> groups;
    std::list<int> l40;
    std::list<int> l44;
    std::list<int> l48;
    std::list<int> l4c;
    void Dump();
};

#pragma code_seg(".text$006608C0")
void Self::Dump()
{
    std::list<Group_006608C0 *>::iterator iend = groups.end();
    for (std::list<Group_006608C0 *>::iterator i = groups.begin(); i != iend; ++i)
    {
        Group_006608C0 *g = *i;
        std::map<unsigned, int>::iterator j = g->cells.begin();
        std::map<unsigned, int>::iterator jend = g->cells.end();
        cRZString s("<");
        for (; j != jend; ++j)
        {
            cRZString t;
            int x, z, x2, z2;
            gGrid_006608C0->GetCell(j->first, &x, &z);
            gGrid_006608C0->GetCell(j->first, &x2, &z2);
            cIGZString &ts = t;
            s.append(ts.Sprintf(" %d,%d", x2, z).ToChar());
        }
        s.append(" >");
        lookup.find(g->cells.begin()->first);
    }
    for (std::list<int>::iterator a = l40.begin(); a != l40.end(); ++a)
    {
    }
    for (std::list<int>::iterator b = l44.begin(); b != l44.rend().base(); ++b)
    {
    }
    for (std::list<int>::iterator b = l48.begin(); b != l48.rend().base(); ++b)
    {
    }
    for (std::list<int>::iterator d = l4c.begin(); d != l4c.end(); ++d)
    {
    }
}

#pragma code_seg()
// submitted: noratheexplora
