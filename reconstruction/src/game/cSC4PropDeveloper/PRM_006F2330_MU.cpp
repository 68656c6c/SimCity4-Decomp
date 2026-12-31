struct E981f_006F2330 { char f0; unsigned char f1; char unknown_0x02[0x22]; int id; char rest[0xc]; };
struct Arr981f_006F2330 { E981f_006F2330 *b, *e; };
struct B981f_006F2330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual Arr981f_006F2330 *Get(); };
struct O981f_006F2330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual B981f_006F2330 *Get(); };
struct Occ981f_006F2330 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual int Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual char GetId(int *out); };
struct LN981f_006F2330 { LN981f_006F2330 *next, *prev; Occ981f_006F2330 *val; };
struct Alloc981f_006F2330 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); };
extern Alloc981f_006F2330 *DAT_00b207e4_006F2330;
struct Fw981f_006F2330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char GetSysServ(unsigned a, unsigned b, void *out); };
Fw981f_006F2330 *RZGetFramework981f_006F2330();
struct AH981f_006F2330 { Alloc981f_006F2330 *p; ~AH981f_006F2330(); };
struct List981f_006F2330 {
    LN981f_006F2330 *head;
    __forceinline List981f_006F2330() {
        head = 0;
        if (!DAT_00b207e4_006F2330) {
            AH981f_006F2330 h;
            h.p = 0;
            Fw981f_006F2330 *fw = RZGetFramework981f_006F2330();
            if (fw) fw->GetSysServ(0x3ae4bea3, 0x3ae4beab, &h.p);
            DAT_00b207e4_006F2330 = h.p;
        }
        LN981f_006F2330 *n = (LN981f_006F2330 *)DAT_00b207e4_006F2330->Alloc(0xc);
        n->next = n;
        n->prev = n;
        head = n;
    }
    ~List981f_006F2330();
};
struct Mgr981f_006F2330 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Collect(List981f_006F2330 *l, O981f_006F2330 *o);
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void Add(Occ981f_006F2330 *o); };
struct Net981f_006F2330 { char pad_u1[0xa14]; Mgr981f_006F2330 *mgr; void Do(O981f_006F2330 *o); };
#pragma code_seg(".text$006F2330")
void Net981f_006F2330::Do(O981f_006F2330 *o)
{
    if (!o)
    {
        return;
    }
    B981f_006F2330 *a = o->Get();
    if (!a)
    {
        return;
    }
    Arr981f_006F2330 *arr = a->Get();
    if (!arr)
    {
        return;
    }
    unsigned n = arr->e - arr->b;
    List981f_006F2330 lst;
    mgr->Collect(&lst, o);
    LN981f_006F2330 * c_7 = *(LN981f_006F2330 * *)&lst.head;
    for (LN981f_006F2330 *p = c_7->next; p != c_7; p = p->next)
    {
        Occ981f_006F2330 *occ = p->val;
        int id;
        if (occ->GetId(&id))
        {
            unsigned i;
            for (i = 0; i < n; i++)
            {
                if (arr->b[i].id == id)
                {
                    break;
                }
            }
            if (i < n && (arr->b[i].f1 & 1))
            {
                mgr->Add(occ);
            }
        }
        occ->Release();
    }
}
#pragma code_seg()
