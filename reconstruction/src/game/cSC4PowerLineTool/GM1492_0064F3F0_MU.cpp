int ClearCellPreviews_00625580_0064F3F0(...);
int FUN_00649910(...);

void __cdecl RZSTLFree_0064F3F0(void*);
struct LN64_0064F3F0 { LN64_0064F3F0* next; LN64_0064F3F0* prev; void* val; };
struct LN64b_0064F3F0 { LN64b_0064F3F0* next; LN64b_0064F3F0* prev; struct PL64_0064F3F0* a; struct PL64_0064F3F0* b; };
struct Sub64_0064F3F0 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16();
    virtual void Show(int, int); };
struct Obj64_0064F3F0 { virtual void p0(); virtual void p1(); virtual void Release();
    virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6();
    virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10();
    virtual void p11(); virtual void p12(); virtual void p13();
    virtual void Set(int);
    int m4; Sub64_0064F3F0 sub; };
struct Mgr64_0064F3F0 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Remove(Sub64_0064F3F0*, int, int); };
struct PL64_0064F3F0 { virtual void p0(); virtual void p1(); virtual void Release(); void FUN_00649910(PL64_0064F3F0*, bool); };
struct Tool64_0064F3F0 {
    char pad_u1[0x48];
    Mgr64_0064F3F0* m48;
    char pad_0x4c[0x38c - 0x4c];
    LN64_0064F3F0* l38c;
    LN64_0064F3F0* l390;
    LN64b_0064F3F0* l394;
    void ClearCellPreviews_00625580_0064F3F0();
    void ClearCellPreviews();
};
#pragma code_seg(".text$0064F3F0")
void Tool64_0064F3F0::ClearCellPreviews()
{
    LN64_0064F3F0* end = l38c;
    LN64_0064F3F0* n;
    for (n = end->next; n != end; n = n->next)
    {
        Obj64_0064F3F0* o = (Obj64_0064F3F0*)n->val;
        Sub64_0064F3F0* s = &o->sub;
        s->Show(0, 0);
        if (m48)
        {
            m48->Remove(s, 1, 0);
            o->Release();
        }
    }
    n = l38c->next;
    while (n != l38c)
    {
        LN64_0064F3F0* t = n;
        n = n->next;
        RZSTLFree_0064F3F0(t);
    }
    l38c->next = l38c;
    l38c->prev = l38c;
    end = l390;
    for (n = end->next; n != end; n = n->next)
    {
        Obj64_0064F3F0* o = (Obj64_0064F3F0*)n->val;
        o->sub.Show(0, 0);
        o->Set(0);
        o->Release();
    }
    n = l390->next;
    while (n != l390)
    {
        LN64_0064F3F0* t = n;
        n = n->next;
        RZSTLFree_0064F3F0(t);
    }
    l390->next = l390;
    l390->prev = l390;
    LN64b_0064F3F0* endb = l394;
    LN64b_0064F3F0* m;
    for (m = endb->next; m != endb; m = m->next)
    {
        if (m->a)
        {
            m->a->FUN_00649910(m->b, 1);
            m->a->Release();
            m->a = 0;
        }
        if (m->b)
        {
            m->b->FUN_00649910(m->b, 1);
            m->b->Release();
            m->b = 0;
        }
    }
    m = l394->next;
    while (m != l394)
    {
        LN64b_0064F3F0* t = m;
        m = m->next;
        RZSTLFree_0064F3F0(t);
    }
    l394->next = l394;
    l394->prev = l394;
    ClearCellPreviews_00625580_0064F3F0();
}
#pragma code_seg()




