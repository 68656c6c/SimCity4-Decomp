//@@block 0047EBB0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct S { void* vp; char* b; char* e; char* c; int x; };
extern void* PTR_FUN_00a80810_0047EBB0;
void* FUN_0090cf54_0047EBB0(unsigned);
void FUN_0090cf63_0047EBB0(void*);
void FUN_0090f574_0047EBB0(S*, const char*, ...);
struct Lot_0047EBB0 { V1 V1 V1 virtual unsigned Id(); virtual void Name(S*); };
struct TabL_0047EBB0;
struct NodeL_0047EBB0 { NodeL_0047EBB0* next; Lot_0047EBB0* val; };
struct ItL_0047EBB0 { NodeL_0047EBB0* n; TabL_0047EBB0* t; NodeL_0047EBB0* FUN_0047c1a0_0047EBB0(); __forceinline void inc() { NodeL_0047EBB0* t = n->next; if (!t) t = FUN_0047c1a0_0047EBB0(); n = t; } };
struct TabL_0047EBB0 {
    int h; void* b; void* e; void* c; int n;
    void FUN_00829bc0(int);
    void FUN_004b0390(ItL_0047EBB0*);
    void FUN_008eba60();
};
struct Src_0047EBB0 { V4 V4 V1 virtual void Fill(TabL_0047EBB0*, int); };
struct Lst_0047EBB0 {
    V64 V16 V16 V1 V1 virtual void Clear();
    V4 V4 V4 V1 virtual void SetText(int, int, char*, int, int, int);
    V16 V1 V1 virtual void Sort(int, int, int, int);
};
struct Win {
    char pad_u1[0x12c];
    Lst_0047EBB0* m12c;
    Src_0047EBB0* m130;
    char pad_u2[0x18];
    int m14c, m150;
    void F();
};
#pragma code_seg(".text$0047EBB0")
void Win::F()
{
    m12c->Clear();
    if (m130)
    {
        TabL_0047EBB0 tab;
        tab.b = 0;
        tab.e = 0;
        tab.c = 0;
        tab.n = 0;
        tab.FUN_00829bc0(100);
        m130->Fill(&tab, 0);
        if (tab.n)
        {
            int row = 0;
            ItL_0047EBB0 it;
            tab.FUN_004b0390(&it);
            if (it.n)
            {
                NodeL_0047EBB0* nx;
                do
                {
                    Lot_0047EBB0* lot = (*(NodeL_0047EBB0* volatile*)&it.n)->val;
                    S s1, s2;
                    s1.b = 0;
                    s1.e = 0;
                    s1.c = 0;
                    char* m = (char*)FUN_0090cf54_0047EBB0(8);
                    s1.b = m;
                    s1.e = m;
                    s1.c = m + 8;
                    *m = 0;
                    s1.vp = &PTR_FUN_00a80810_0047EBB0;
                    s1.x = 0;
                    s2.b = 0;
                    s2.e = 0;
                    s2.c = 0;
                    m = (char*)FUN_0090cf54_0047EBB0(8);
                    s2.b = m;
                    s2.e = m;
                    s2.c = m + 8;
                    *m = 0;
                    s2.vp = &PTR_FUN_00a80810_0047EBB0;
                    s2.x = 0;
                    FUN_0090f574_0047EBB0(&s1, "0x%08x", lot->Id());
                    lot->Name(&s2);
                    m12c->SetText(0, row, s1.b, (int)(s1.e - s1.b), 1, 0);
                    m12c->SetText(1, row, s2.b, (int)(s2.e - s2.b), 1, 0);
                    row++;
                    s2.vp = &PTR_FUN_00a80810_0047EBB0;
                    if (s2.b)
                    {
                        FUN_0090cf63_0047EBB0(s2.b);
                    }
                    s1.vp = &PTR_FUN_00a80810_0047EBB0;
                    if (s1.b != 0)
                    {
                        FUN_0090cf63_0047EBB0(s1.b);
                    }
                    it.inc();
                }
                while (it.n);
            }
        }
        Lst_0047EBB0* c_178 = m12c;
        if (c_178)
        {
            c_178->Sort(m14c, m150, 1, 0);
        }
        tab.FUN_008eba60();
        if (tab.b)
        {
            FUN_0090cf63_0047EBB0(tab.b);
        }
    }
}
#pragma code_seg()
