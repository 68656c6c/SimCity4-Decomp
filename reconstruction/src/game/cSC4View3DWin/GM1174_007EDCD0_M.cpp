struct Item879 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); };
struct Nd879 { char color; char p[3]; Nd879* parent; Nd879* left; Nd879* right; int key; Item879* val; };
struct Map879 { Nd879* h; unsigned n; int pad; char Erase(Nd879*); };
struct CV879 {
    virtual void vfn_0x0(); virtual void AddRef(); virtual void Release(); virtual void vfn_0xc(); virtual void Add(Item879*);
    CV879* Ctor();
};
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct View879 {
    void AddAutomata(int, Map879*);
    short Invoke(int, int, int, CV879*, unsigned, int);
    void DoEarnedVehicleCatalogView(int a1, int a2, int a3, int a4);
};
#pragma code_seg(".text$007EDCD0")
void View879::DoEarnedVehicleCatalogView(int a1, int a2, int a3, int a4)
{
    Map879 m;
    m.h = 0;
    m.h = (Nd879*)RZSTLAlloc(0x18);
    m.n = 0;
    m.h->color = 0;
    m.h->parent = 0;
    m.h->left = m.h;
    m.h->right = m.h;
    if (a3)
    {
        void* mem = operator new(0x140);
        CV879* v = mem ? ((CV879*)mem)->Ctor() : 0;
        if (v)
        {
            v->AddRef();
        }
        AddAutomata(a3, &m);
        for (Nd879* it = m.h->left; it != m.h;)
        {
            v->Add(it->val);
            it->val->Release();
            Nd879* x = it;
            if (it->right)
            {
                x = it->right;
                while (x->left)
                {
                    x = x->left;
                }
            }
            else
            {
                Nd879* p = it->parent;
                while (x == p->right)
                {
                    x = p;
                    p = p->parent;
                }
                if (x->right != p)
                {
                    x = p;
                }
            }
            it = x;
        }
        Invoke(a2 + 0x6bb2e4bc, a1, a2, v, 0x14215edd, a4);
        if (v)
        {
            v->Release();
        }
    }
    if (m.n)
    {
        m.Erase(m.h->parent);
        m.h->left = m.h;
        m.h->parent = 0;
        m.h->right = m.h;
        m.n = 0;
    }
    if (m.h)
    {
        RZSTLFree(m.h);
    }
}
#pragma code_seg()








