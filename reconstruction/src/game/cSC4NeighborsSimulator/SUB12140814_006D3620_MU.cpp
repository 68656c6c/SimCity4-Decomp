#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct G1002f_Deal_006D3620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual int GetAmount(); };
struct G1002f_Node_006D3620 { G1002f_Node_006D3620* next; G1002f_Node_006D3620* prev; G1002f_Deal_006D3620* val; };
struct G1002f_Alloc_006D3620 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void* Alloc(unsigned); };
struct G1002f_Svc_006D3620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned, unsigned, void*); };
G1002f_Svc_006D3620* __cdecl G1002f_GetSvc_006D3620();
extern G1002f_Alloc_006D3620* g1002_b20d58_006D3620;
struct G1002f_Ref_006D3620 { void* p; void Done(); };
struct G1002f_List_006D3620 {
    G1002f_Node_006D3620* head;
    __forceinline G1002f_List_006D3620() : head(0) {
        if (!g1002_b20d58_006D3620) {
            G1002f_Ref_006D3620 t; t.p = 0;
            G1002f_Svc_006D3620* s = G1002f_GetSvc_006D3620();
            if (s) s->Get(0x3ae4bea3, 0x3ae4beab, &t.p);
            g1002_b20d58_006D3620 = (G1002f_Alloc_006D3620*)t.p;
            t.Done();
        }
        G1002f_Node_006D3620* h = (G1002f_Node_006D3620*)g1002_b20d58_006D3620->Alloc(0xc);
        h->next = h; h->prev = h;
        head = h;
    }
    ~G1002f_List_006D3620();
};
bool __cdecl G1002f_GetPropF_006D3620(void*, unsigned, float*);
struct G1002f_City_006D3620 { V16 V16 V16 V4 V1 V1 virtual double S54(int); V1 virtual double S56(int); V1 virtual double S58(int); V1 virtual double S60(int); };
struct G1002f_PH_006D3620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void* GetProps(); };
struct G1002f_CitySvc_006D3620 { V16 V16 V4 virtual G1002f_City_006D3620* GetCity(); };
extern G1002f_CitySvc_006D3620* g1002_b43c94_006D3620;
inline const double& G1002f_Min_006D3620(const double& a, const double& b) { return b < a ? b : a; }
inline const double& G1002f_Max_006D3620(const double& a, const double& b) { return a < b ? b : a; }
struct G1002f_Sim_006D3620 {
    V16 V4 V4 V4 V1 virtual void GetDeals_006D3620(unsigned, G1002f_City_006D3620*, G1002f_List_006D3620*);
    V4 V1 V1 V1 virtual G1002f_PH_006D3620* GetPH_006D3620();
    double GetDealMaxAmount(unsigned type, G1002f_City_006D3620* other);
};
#pragma code_seg(".text$006D3620")


double G1002f_Sim_006D3620::GetDealMaxAmount(unsigned type, G1002f_City_006D3620* other)
{
    G1002f_City_006D3620* mine = g1002_b43c94_006D3620->GetCity();
    double v = 0.0;
    if (other)
    {
        void* props = GetPH_006D3620()->GetProps();
        float base = 1.0f;
        float amt = 0.0f;
        G1002f_GetPropF_006D3620(props, 0xea4ad2ff, &base);
        double r2 = 0.0;
        double r1 = 0.0;
        G1002f_City_006D3620* src = other;
        G1002f_City_006D3620* dst = mine;
        int kind = 1;
        bool flag = true;
        switch (type)
        {
        case 0x4773ffe0:
            flag = false;
        case 0x4773ffe1:
            kind = 1;
            G1002f_GetPropF_006D3620(props, 0xea46932c, &amt);
            break;
        case 0x4773ffe2:
            flag = false;
        case 0x4773ffe3:
            kind = 2;
            G1002f_GetPropF_006D3620(props, 0x6a469337, &amt);
            break;
        case 0x4773ffe4:
            flag = false;
        case 0x4773ffe5:
            kind = 3;
            G1002f_GetPropF_006D3620(props, 0x8a46933d, &amt);
            break;
        }
        G1002f_List_006D3620 deals;
        GetDeals_006D3620(type, src, &deals);
        double paid = 0.0;
        if (deals.head->next != deals.head)
        {
            paid = (double)deals.head->next->val->GetAmount();
        }
        if (!flag)
        {
            dst = src; src = mine;
        }
        double have = src->S60(kind) + src->S54(kind);
        amt = amt / base + 1.0f;
        double cap = (have < amt) ? amt : have;
        r1 = base * cap - (src->S58(kind) + src->S56(kind) - paid);
        double d1 = dst->S58(kind) + dst->S56(kind);
        r2 = d1 - (dst->S60(kind) + dst->S54(kind) - paid);
        const double& m = G1002f_Min_006D3620(r1, r2);
        v = m;
        if (v < 0.0)
        {
            v = 0.0;
        }
    }
    return v;
}


#pragma code_seg()
