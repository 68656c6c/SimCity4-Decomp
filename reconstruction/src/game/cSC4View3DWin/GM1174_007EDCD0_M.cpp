//@@block 007EDCD0
struct Item879 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); };
struct Nd879 { char color; char p[3]; Nd879* parent; Nd879* left; Nd879* right; int key; Item879* val; };
struct Map879 { Nd879* h; unsigned n; int pad; char Erase(Nd879*); };
struct CV879 {
    virtual void vfn_0x0(); virtual void AddRef(); virtual void Release(); virtual void vfn_0xc(); virtual void Add(Item879*);
    CV879* Ctor();
};
void* __cdecl FUN_0090cf54(unsigned);
void* __cdecl FUN_005e55e0(unsigned);
void __cdecl FUN_0090cf63(void*);
struct View879 {
    void AddAutomata(int, Map879*);
    short Invoke(int, int, int, CV879*, unsigned, int);
    void DoEarned(int a1, int a2, int a3, int a4);
};
#pragma code_seg(".text$007EDCD0")
void View879::DoEarned(int a1, int a2, int a3, int a4)
{
    Map879 m;
    m.h = 0;
    m.h = (Nd879*)FUN_0090cf54(0x18);
    m.n = 0;
    m.h->color = 0;
    m.h->parent = 0;
    m.h->left = m.h;
    m.h->right = m.h;
    if (a3)
    {
        void* mem = FUN_005e55e0(0x140);
        CV879* v = mem ? ((CV879*)mem)->Ctor() : 0;
        if (v)
        {
            v->AddRef();
        }
        AddAutomata(a3, &m);
        for (Nd879* it = m.h->left; it != m.h;)
        {
            v->Add(it->val);
            Item879* c_21 = it->val;
            c_21->Release();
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
        FUN_0090cf63(m.h);
    }
}
#pragma code_seg()








