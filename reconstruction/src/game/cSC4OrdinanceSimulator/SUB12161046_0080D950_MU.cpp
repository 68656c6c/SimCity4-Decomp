template <class T> struct W_prmw_0080D950 { T v; W_prmw_0080D950() {} W_prmw_0080D950(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0080D950 &operator=(T x) { v = x; return *this; } };
struct Ord87_0080D950 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int S6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual bool S17();
    virtual bool S18();
    virtual void vfn_0x4c();
    virtual __int64 S20();
    virtual bool S21();
    virtual void vfn_0x58();
    virtual bool S23();
};
struct Msg87_0080D950 {
    virtual void vfn_0x00();
    virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void SetType(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void S12(void*);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void S33(void*);
    Msg87_0080D950* Ctor();
};
struct Srv87_0080D950 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Post(Msg87_0080D950*, int); };
extern Srv87_0080D950* g_pMsgServer87_0080D950;
void* __cdecl Msg87New_0080D950(unsigned int);

struct Node87_0080D950 { W_prmw_0080D950<int> color; Node87_0080D950* parent; Node87_0080D950* left; Node87_0080D950* right; W_prmw_0080D950<int> key; Ord87_0080D950* val; };

__forceinline Node87_0080D950* Next87_0080D950(Node87_0080D950* n)
{
    if (n->right != 0) {
        n = n->right;
        while (n->left != 0) n = n->left;
    } else {
        Node87_0080D950* y = n->parent;
        while (n == y->right) { n = y; y = y->parent; }
        if (n->right != y) n = y;
    }
    return n;
}

struct OrdSim87_0080D950 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void S10_0080D950(int, bool);
    char pad[0xc];
    __int64 mExpense;
    __int64 mIncome;
    __int64 mNet;
    Node87_0080D950* mHead;
    void DoMonthlySimulation();
};

#pragma code_seg(".text$0080D950")
void OrdSim87_0080D950::DoMonthlySimulation()
{
    __int64 v;
    mExpense = 0;
    mIncome = 0;
    if (mNet > 0)
    {
        mIncome = mNet;
    }
    else
    {
        mExpense = -mNet;
    }
    mNet = 0;
    Node87_0080D950* head = mHead;
    for (Node87_0080D950* n = head->left; n != head; n = Next87_0080D950(n))
    {
        Ord87_0080D950* o = n->val;
        if (o->S18())
        {
            if (o->S23())
            {
                v = o->S20();
                if (0 < v)
                {
                    mIncome += v;
                }
                else
                {
                    mExpense -= v;
                }
            }
        }
        if (o->S17())
        {
            if (o->S21() == 0)
            {
                S10_0080D950(o->S6(), false);
            }
        }
        else
        {
            if (o->S21())
            {
                S10_0080D950(o->S6(), true);
            }
        }
    }
    Srv87_0080D950* s = g_pMsgServer87_0080D950;
    Msg87_0080D950* p = (Msg87_0080D950*)Msg87New_0080D950(0x2c);
    Msg87_0080D950* m = p ? p->Ctor() : 0;
    m->AddRef();
    m->SetType(0xc8ea5018);
    m->S12(this);
    m->S33(this);
    s->Post(m, 0);
    m->Release();
}
#pragma code_seg()
