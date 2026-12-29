//@@block 006FA070
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" void* FUN_0090cf54_006FA070(unsigned);
extern "C" void FUN_0090cf63_006FA070(void*);
extern void* PTR_FUN_00a80810_006FA070[];
extern int DAT_00b4af90_006FA070;
template <class T> struct W_prmw_006FA070 { T v; W_prmw_006FA070() {} W_prmw_006FA070(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006FA070 &operator=(T x) { v = x; return *this; } };
struct Stats_006FA070 { int a, b, c, d, e; W_prmw_006FA070<float> f; };
struct ZS_006FA070 {
    void* vt; char* b; char* e; char* c; int x;
    __forceinline ZS_006FA070() {
        b = 0; e = 0; c = 0;
        char* p = (char*)FUN_0090cf54_006FA070(8);
        b = p; e = p; c = p + 8; *p = 0;
        vt = PTR_FUN_00a80810_006FA070; x = 0;
    }
    __forceinline ~ZS_006FA070() { vt = PTR_FUN_00a80810_006FA070; if (b) FUN_0090cf63_006FA070(b); }
};
struct Info : ZS_006FA070 { Stats_006FA070 st; int m2c, m30, m34; int pad[2]; };
struct Item_006FA070 { V16 V4 V1 V1 virtual char f22(int); };
struct LNode_006FA070 { LNode_006FA070* next; LNode_006FA070* prev; Item_006FA070* val; };
struct LVec_006FA070 { LNode_006FA070** b; LNode_006FA070** e; };
struct IVec_006FA070 { int* b; int* e; };
struct Res_006FA070 { char p[0x14]; Stats_006FA070 st; };
struct Sim6_006FA070 {
    V16 V4 V4 V1 V1 virtual void f26_006FA070(Item_006FA070*, Info*);
    virtual void f27_006FA070(Item_006FA070*, Info*);
    int Collect(LVec_006FA070* lists, Res_006FA070* res, char flag, IVec_006FA070* types);
};
#pragma code_seg(".text$006FA070")
int Sim6_006FA070::Collect(LVec_006FA070* lists, Res_006FA070* res, char flag, IVec_006FA070* types)
{
    Info info;
    res->st.a = 0;
    res->st.b = 0;
    res->st.c = 0;
    res->st.d = 0;
    res->st.e = 0;
    *(int*)&res->st.f = DAT_00b4af90_006FA070;
    *(int*)&info.st.f = 0;
    info.m2c = 0;
    info.m34 = 0;
    int count = 0;
    for (unsigned i = 0; i < (unsigned)(lists->e - lists->b); ++i)
    {
        LNode_006FA070* h = lists->b[i];
        for (LNode_006FA070* n = h->next; n != h; n = n->next)
        {
            Item_006FA070* it = n->val;
            char found = 0;
            for (unsigned j = 0; j < (unsigned)(types->e - types->b); ++j)
            {
                if (found)
                {
                    break;
                }
                if (it->f22(types->b[j]))
                {
                    found = 1;
                }
            }
            if (found)
            {
                if (flag)
                {
                    f26_006FA070(it, &info);
                }
                else
                {
                    f27_006FA070(it, &info);
                }
                res->st.a += info.st.a;
                res->st.b += info.st.b;
                res->st.c += info.st.c;
                res->st.d += info.st.d;
                res->st.e += info.st.e;
                res->st.f += info.st.f;
                ++count;
            }
        }
    }
    return count;
}
#pragma code_seg()


