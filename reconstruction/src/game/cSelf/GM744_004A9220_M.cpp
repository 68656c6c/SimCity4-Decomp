typedef unsigned int u32;
void RZSTLFree(void *block);
void *RZSTLAlloc(unsigned size);
struct Node { Node* next; Node* prev; void* val; };
struct IAlloc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Node* Alloc(unsigned n); virtual void Free(void* p); };
struct ISys {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(u32, u32, IAlloc**); };
ISys* __cdecl FUN_008793ec();
struct SP { IAlloc* p; void dtor(); };
extern IAlloc* DAT_00b207e0;
extern IAlloc* DAT_00b207dc;
__forceinline IAlloc* getAlloc(IAlloc*& slot) {
    if (slot == 0) {
        SP sp;
        sp.p = 0;
        ISys* s = FUN_008793ec();
        if (s) s->Get(0x3ae4bea3, 0x3ae4beab, &sp.p);
        slot = sp.p;
        sp.dtor();
    }
    return slot;
}
struct PList {
    Node* head;
    void clearA();
    void clearB();
};
__forceinline Node* mkList(IAlloc*& slot) {
    Node* n = getAlloc(slot)->Alloc(0xc);
    n->next = n;
    n->prev = n;
    return n;
}
struct Conn {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Id();
    virtual void Pos(int*, int*);
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void* Owner();
};
struct City {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Conns(PList*); };
struct Region {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Cities(PList*, int); };
extern Region* DAT_00b43d8c;
char __cdecl FUN_006ceba0(City*, int, int, int*, int*);
struct Entry { int id; int a; int b; char flag; char unknown_0x0d[3]; };
__forceinline const u32& max_(const u32& a, const u32& b) { return a < b ? b : a; }
struct cSelf {
    char p[0x94];
    Entry* b; Entry* e; Entry* c;
    void Run();
};
#pragma code_seg(".text$004A9220")
void cSelf::Run() {
    Region* rg = DAT_00b43d8c;
    PList outer;
    outer.head = 0;
    outer.head = mkList(DAT_00b207e0);
    rg->Cities(&outer, 1);
    Node* it = outer.head->next;
    if (it != outer.head) {
        do {
            City* city = (City*)it->val;
            PList inner;
            inner.head = 0;
            inner.head = mkList(DAT_00b207dc);
            city->Conns(&inner);
            Node* n = inner.head->next;
            if (n != inner.head) {
                do {
                    Conn* cn = (Conn*)n->val;
                    if (cn->Owner() == this) {
                        int pa, pb, va, vb;
                        cn->Pos(&pa, &pb);
                        FUN_006ceba0(city, pa, pb, &va, &vb);
                        Entry en;
                        en.id = cn->Id();
                        en.a = va;
                        en.b = vb;
                        en.flag = 1;
                        Entry* cur = e;
                        if (cur != c) {
                            if (cur) *cur = en;
                            e++;
                        } else {
                            u32 one = 1;
                            u32 old = cur - b;
                            u32 len = max_(old, one) + old;
                            Entry* nb;
                            if (len) nb = (Entry*)RZSTLAlloc(len << 4);
                            else nb = 0;
                            Entry* src = b;
                            Entry* d = nb;
                            for (; src != cur; src++, d++) {
                                if (d) *d = *src;
                            }
                            if (d) *d = en;
                            Entry* ne = d + 1;
                            if (b) RZSTLFree(b);
                            b = nb;
                            c = nb + len;
                            e = ne;
                        }
                    }
                    n = n->next;
                } while (n != inner.head);
            }
            inner.clearA();
            Node* ih = inner.head;
            getAlloc(DAT_00b207dc)->Free(ih);
            it = it->next;
        } while (it != outer.head);
    }
    outer.clearB();
    Node* oh = outer.head;
    getAlloc(DAT_00b207e0)->Free(oh);
}
#pragma code_seg()

