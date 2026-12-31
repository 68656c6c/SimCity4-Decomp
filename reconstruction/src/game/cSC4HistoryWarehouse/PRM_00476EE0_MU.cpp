struct Lk12_00476EE0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual unsigned Now(); };
extern Lk12_00476EE0* DAT_00b43d5c_00476EE0;
struct Date12_00476EE0 { int a; unsigned day; Date12_00476EE0(); };
struct Elem12_00476EE0 { int val; Date12_00476EE0 d; };
struct LN12_00476EE0 { LN12_00476EE0* next; LN12_00476EE0* prev; Elem12_00476EE0 e; };
struct LIt12_00476EE0 { LN12_00476EE0* n; LIt12_00476EE0(LN12_00476EE0* x) : n(x) {} LIt12_00476EE0(const LIt12_00476EE0& o) : n(o.n) {} };
struct List12_00476EE0 {
    LN12_00476EE0* head;
    LIt12_00476EE0 erase(LIt12_00476EE0 pos);
    void push_back(const Elem12_00476EE0& e);
    bool empty() const { return head->next == head; }
    unsigned size() const { unsigned c = 0; for (LN12_00476EE0* q = head->next; q != head; q = q->next) ++c; return c; }
};
struct MN12_00476EE0 { char pad_u1[0x14]; List12_00476EE0 list; unsigned max; };
struct MIt12_00476EE0 { MN12_00476EE0* n; MIt12_00476EE0() {} };
struct Hist12_00476EE0 {
	char pad_u2[0xc]; MN12_00476EE0* end;
	MIt12_00476EE0 GetKeyVector_00476EE0(int key);
	bool Store(int key, int val);
};
#pragma code_seg(".text$00476EE0")
bool Hist12_00476EE0::Store(int key, int val)
{
    MIt12_00476EE0 it = GetKeyVector_00476EE0(key);
    MN12_00476EE0* n = it.n;
    if (n == end)
    {
        return false;
    }
    Lk12_00476EE0* lk = DAT_00b43d5c_00476EE0;
    if (lk)
    {
        lk->AddRef();
    }
    int now = lk->Now();
    List12_00476EE0& l = n->list;
    unsigned last = l.empty() ? 0 : l.head->prev->e.d.day;
    if (now <= last)
    {
        l.head->prev->e.val = val;
        lk->Release();
        return true;
    }
    Elem12_00476EE0 e;
    e.d.day = now;
    e.val = val;
    unsigned mx = n->max;
    if (mx != 0)
    {
        LN12_00476EE0* h = l.head;
        LN12_00476EE0* b = h->next;
        unsigned c = 0;
        for (LN12_00476EE0* q = h->next; q != h; q = q->next)
        {
            ++c;
        }
        if (c >= mx)
        {
            l.erase(LIt12_00476EE0(b));
        }
    }
    l.push_back(e);
    lk->Release();
    return true;
}
#pragma code_seg()
