//@@block 0080D950
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

template <class T> struct W_prmw_0080D950 { T v; W_prmw_0080D950() {} W_prmw_0080D950(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0080D950 &operator=(T x) { v = x; return *this; } };
struct Ord87_0080D950 {
    V4 V1 V1
    virtual int S6();
    V4 V4 V1 V1
    virtual bool S17();
    virtual bool S18();
    V1
    virtual __int64 S20();
    virtual bool S21();
    V1
    virtual bool S23();
};
struct Msg87_0080D950 {
    V1
    virtual void AddRef();
    virtual void Release();
    V1 V1
    virtual void SetType(unsigned);
    V4 V1 V1
    virtual void S12(void*);
    V16 V4
    virtual void S33(void*);
    Msg87_0080D950* Ctor();
};
struct Srv87_0080D950 { V4 virtual bool Post(Msg87_0080D950*, int); };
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
    V4 V4 V1 V1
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
        Ord87_0080D950* c_36 = n->val;
        Ord87_0080D950* o = c_36;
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
        Ord87_0080D950* c_67 = o;
        if (c_67->S17())
        {
            Ord87_0080D950* c_66 = c_67;
            if (c_66->S21() == 0)
            {
                S10_0080D950(c_66->S6(), false);
            }
        }
        else
        {
            if (c_67->S21())
            {
                S10_0080D950(c_67->S6(), true);
            }
        }
    }
    Srv87_0080D950* s = g_pMsgServer87_0080D950;
    Msg87_0080D950* p = (Msg87_0080D950*)Msg87New_0080D950(0x2c);
    Msg87_0080D950* c_19 = p;
    Msg87_0080D950* m = c_19 ? c_19->Ctor() : 0;
    m->AddRef();
    m->SetType(0xc8ea5018);
    m->S12(this);
    m->S33(this);
    s->Post(m, 0);
    m->Release();
}
#pragma code_seg()


// submitted: ploppable-llama; model claude-opus-5-5
