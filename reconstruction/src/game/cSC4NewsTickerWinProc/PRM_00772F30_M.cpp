#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct O_772F30 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int prio(); };
struct N_772F30 { N_772F30 *next; N_772F30 *prev; O_772F30 *val; };
void *RZSTLAlloc(unsigned size);
struct S_772F30 {
    char pad_u1[0x40];
    N_772F30 *list;
    void FUN_00772f30(O_772F30 *p);
};
#pragma code_seg(".text$00772F30")
void S_772F30::FUN_00772f30(O_772F30 *p)
{
    N_772F30 * c_46 = list;
    N_772F30 *hdr = c_46;
    N_772F30 *n;
    for (n = hdr->next; n != hdr; n = n->next)
    {
        O_772F30 *o = n->val;
        if (o)
        {
            o->AddRef();
        }
        if (p == o)
        {
            O_772F30 * c_5 = o;
            if (c_5)
            {
                o->Release();
            }
            return;
        }
        if (o)
        {
            o->Release();
        }
    }
    for (n = list->next; n != hdr; n = n->next)
    {
        O_772F30 *o = n->val;
        if (p->prio() >= o->prio())
        {
            p->AddRef();
            N_772F30 *nn = (N_772F30 *)RZSTLAlloc(0xc);
            O_772F30 **s = &nn->val;
            if (s)
            {
                *s = p;
                p->AddRef();
            }
            N_772F30 *pv = n->prev;
            nn->next = n;
            nn->prev = pv;
            pv->next = nn;
            n->prev = nn;
            p->Release();
            return;
        }
    }
    if (p)
    {
        p->AddRef();
    }
    N_772F30 *h = list;
    N_772F30 *nn = (N_772F30 *)RZSTLAlloc(0xc);
    O_772F30 **s = &nn->val;
    if (s)
    {
        *s = p;
        if (p)
        {
            p->AddRef();
        }
    }
    N_772F30 *pv = h->prev;
    nn->next = h;
    nn->prev = pv;
    pv->next = nn;
    h->prev = nn;
    if (p)
    {
        p->Release();
    }
}
#pragma code_seg()
