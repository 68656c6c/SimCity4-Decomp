struct DemKey_006A8790 { unsigned type, group, inst; };
struct DemIntVec_006A8790 { int* b; int* e; int* c; };
struct DemProp_006A8790 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void* GetData(unsigned id); };
struct DemRes_006A8790 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual DemProp_006A8790* GetProp(); };
struct DemResMgr_006A8790 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(DemKey_006A8790* key, unsigned iid, DemRes_006A8790** out, int a, int b); };
struct DemAgents_006A8790 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual unsigned List(unsigned* ids, unsigned* count);
    virtual void vfn_0x34();
    virtual char Find(unsigned id, DemKey_006A8790* out); };
struct DemCurve_006A8790 { void* data; int m4, m8, mc; DemCurve_006A8790* Ctor(); char SetResponseCurveData(void* d); };
extern DemAgents_006A8790* DAT_00b43d68_006A8790;
extern DemResMgr_006A8790* DAT_00b43ca8_006A8790;
void RZSTLFree(void *block);
extern "C" void FUN_005fd480_006A8790(DemProp_006A8790*, unsigned, int*);
extern "C" char FUN_005ffcc0_006A8790(DemProp_006A8790*, unsigned, DemIntVec_006A8790*);
extern "C" char FUN_005fd4f0_006A8790(DemProp_006A8790*, unsigned, float*);
extern "C" char FUN_005ff510_006A8790(DemProp_006A8790*, unsigned, DemIntVec_006A8790*);
struct DemSim_006A8790 {
    char unknown_0x00[0x68]; int m_68[12];
    char pad_0x98[0xb0 - 0x98]; DemCurve_006A8790* m_b0; DemCurve_006A8790* m_b4; int m_b8; int* m_bc;
    char pad_0xc0[0xc8 - 0xc0]; float m_c8, m_cc, m_d0, m_d4, m_d8;
    void AddToAgentEffectMap_006A8790(unsigned id, DemKey_006A8790* key);
    void ReadSimulatorTunableValues();
};
__forceinline void DemLoadCurve_006A8790(DemProp_006A8790* prop, unsigned id, DemCurve_006A8790** field)
{
    void* d = prop->GetData(id);
    if (d)
    {
        if (!*field)
        {
            DemCurve_006A8790* mem = (DemCurve_006A8790*)operator new(0x10);
            *field = mem ? mem->Ctor() : 0;
        }
        (*field)->SetResponseCurveData(d);
    }
    else
    {
        DemCurve_006A8790* c = *field;
        if (c)
        {
            if (c->data)
                RZSTLFree(c->data);
            operator delete(c);
            *field = 0;
        }
    }
}
#pragma code_seg(".text$006A8790")
void DemSim_006A8790::ReadSimulatorTunableValues()
{
    DemAgents_006A8790* agents = DAT_00b43d68_006A8790;
    unsigned count = 0;
    count = agents->List(0, &count);
    unsigned* ids = (unsigned*)operator new(count * 4);
    agents->List(ids, &count);
    for (unsigned i = 0; i < count; i++)
    {
        DemKey_006A8790 k;
        k.type = 0;
        k.group = 0;
        k.inst = 0;
        if (agents->Find(ids[i], &k))
        {
            AddToAgentEffectMap_006A8790(ids[i], &k);
        }
    }
    operator delete(ids);
    DemKey_006A8790 key;
    key.type = 0x6534284a;
    key.group = 0xe7e2c2db;
    key.inst = 0x4a1f3ce6;
    DemRes_006A8790* res = 0;
    if (DAT_00b43ca8_006A8790->Get(&key, 0xa52160f5, &res, 0, 0))
    {
        DemProp_006A8790* prop = res->GetProp();
        DemLoadCurve_006A8790(prop, 0x4a1f38b5, &m_b0);
        DemLoadCurve_006A8790(prop, 0x4a1f38b6, &m_b4);
        int* pi = &m_b8;
        *pi = 0x5a;
        FUN_005fd480_006A8790(prop, 0x4a1f38b7, pi);
        DemIntVec_006A8790 v;
        v.b = 0;
        v.e = 0;
        v.c = 0;
        if (FUN_005ffcc0_006A8790(prop, 0x4a1f38c5, &v))
        {
            for (int i = 0; i < 13; i++)
            {
                m_bc[i] = v.b[i];
            }
        }
        else
        {
            for (int i = 0; i < 13; i++)
            {
                m_bc[i] = 0;
            }
        }
        float* pf;
        pf = &m_c8;
        *pf = 1.0f;
        FUN_005fd4f0_006A8790(prop, 0x4a1f38c6, pf);
        pf = &m_cc;
        *pf = 2.0f;
        FUN_005fd4f0_006A8790(prop, 0x4a1f38c7, pf);
        pf = &m_d0;
        *pf = 20.0f;
        FUN_005fd4f0_006A8790(prop, 0x4a1f38c8, pf);
        pf = &m_d4;
        *pf = 0.1f;
        FUN_005fd4f0_006A8790(prop, 0x4a1f38c9, pf);
        pf = &m_d8;
        *pf = 20.0f;
        FUN_005fd4f0_006A8790(prop, 0x4a1f38ca, pf);
        DemIntVec_006A8790 w;
        w.b = 0;
        w.e = 0;
        w.c = 0;
        if (FUN_005ff510_006A8790(prop, 0x8a63f2a1, &w))
        {
            int i = 0;
            int* dst = m_68;
            if (i < 12)
            {
                do
                {
                    *dst = w.b[i];
                    i++;
                    dst++;
                }
                while (i < 12);
            }
        }
        else
        {
            for (int i = 0; i < 12; i++)
                m_68[i] = 100;
        }
        if (w.b)
        {
            RZSTLFree(w.b);
        }
        if (v.b)
        {
            RZSTLFree(v.b);
        }
    }
    if (res)
    {
        res->Release();
    }
}
