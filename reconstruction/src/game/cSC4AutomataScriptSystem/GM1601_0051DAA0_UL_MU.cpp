#include <hash_map>
#include <string>
#include <vector>
void RZSTLFree(void *block);
extern "C" void *memmove(void *, const void *, unsigned);
struct LVal_0051DAA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void s28(int); };
struct LNode_0051DAA0 { LNode_0051DAA0 *next, *prev; LVal_0051DAA0 val; };
struct Scr_0051DAA0 { char pad_u1[0x18]; unsigned id; char pad_0x1c[0x78 - 0x1c]; std::vector<unsigned long> vec; LNode_0051DAA0 *list; };
typedef std::hash_map<std::string, Scr_0051DAA0*> HM_0051DAA0;
struct H2_0051DAA0 { char m[0x10]; unsigned long v; };
__forceinline unsigned *ucopy_0051DAA0(unsigned *f, unsigned *l, unsigned *d) {
    unsigned *r;
    if (f == l) {
        r = d;
    } else {
        unsigned n = (char *)l - (char *)f;
        memmove(d, f, n);
        r = (unsigned *)((char *)d + n);
    }
    return r;
}
struct Sys_0051DAA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual H2_0051DAA0 *s7_0051DAA0(LVal_0051DAA0 *);
    char p[0x88]; HM_0051DAA0 tbl;
    char F();
};
#pragma code_seg(".text$0051DAA0")
char Sys_0051DAA0::F()
{
    char junk;
    HM_0051DAA0::iterator it;
    for (it = tbl.begin(); it != tbl.end(); ++it)
    {
        Scr_0051DAA0 *s = (*it).second;
        if (s->id == 0x4a1628c5 || s->id == 0x6a1628ba)
        {
            LNode_0051DAA0 **l = &s->list;
            std::vector<unsigned long> *v = &s->vec;
            if (l && v)
            {
                v->clear();
                LNode_0051DAA0 *p = (*l)->next;
                if (p != *l)
                {
                    do
                    {
                        H2_0051DAA0 *h = s7_0051DAA0(&p->val);
                        if (h)
                        {
                            v->push_back(h->v);
                        }
                        p = p->next;
                    }
                    while (p != *l);
                }
                LNode_0051DAA0 *q = (*l)->next;
                if (q != *l)
                {
                    do
                    {
                        LNode_0051DAA0 *d = q;
                        q = q->next;
                        d->val.s28(0);
                        RZSTLFree(d);
                    }
                    while (q != *l);
                }
                (*l)->next = *l;
                (*l)->prev = *l;
            }
        }
    }
    return 1;
}
#pragma code_seg()


