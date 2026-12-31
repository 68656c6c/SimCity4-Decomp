struct E_004F5AF0 { int a, b, c, id; };
struct G_004F5AF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c(); virtual void d(); virtual void e();
    virtual void Notify(unsigned k, E_004F5AF0 *e, int x, int y, int z); };
struct N_004F5AF0 { N_004F5AF0 *next, *prev; E_004F5AF0 *val; };
extern G_004F5AF0 *DAT_00b21aec;
void RZSTLFree(void *block);
struct S_004F5AF0 {
    char unknown_0x00[0x28];
    N_004F5AF0 *head;
    char pad_0x2c[0x34 - 0x2c];
    int count;
    unsigned char Chk(E_004F5AF0 *x);
    bool F(E_004F5AF0 *x);
};
#pragma code_seg(".text$004F5AF0")
bool S_004F5AF0::F(E_004F5AF0 *x)
{
    if (!x)
    {
        return false;
    }
    if (!(Chk(x)))
    {
        return true;
    }
    N_004F5AF0 *h;
    h = head;
    N_004F5AF0 *n = h->next;
    if (n != h)
    {
        int id = x->id;
        E_004F5AF0 *e;
        for (;;)
        {
            if (n == h)
            {
                return true;
            }
            e = n->val;
            if (e->id == id)
            {
                break;
            }
            n = n->next;
        }
        if (DAT_00b21aec)
        {
            DAT_00b21aec->Notify(0x6a451908, e, 0, 0, 0);
        }
        N_004F5AF0 *nx = n->next;
        N_004F5AF0 *pv = n->prev;
        pv->next = nx;
        nx->prev = pv;
        RZSTLFree(n);
        count--;
        operator delete(e);
    }
    return true;
}
#pragma code_seg()
