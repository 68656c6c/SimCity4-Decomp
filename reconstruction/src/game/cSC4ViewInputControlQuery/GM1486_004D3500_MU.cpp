#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Q4_004D3500 { int a, b, c, d; };
struct IVar_004D3500 { V1 virtual void AddRef(); virtual void Release(); V16 V4 V1 V1 V1 virtual void SetInt(int v); V16 V16 V4 V4 V4 V1 V1 virtual int* GetPtr(); };
struct IProp_004D3500 { V16 V16 V16 virtual Q4_004D3500* GetQuad(); V4 V1 virtual void SetQuad(Q4_004D3500* q); V16 V16 V16 V4 V4 V1 V1 virtual bool GetVar(unsigned id, IVar_004D3500** out); virtual void SetVar(unsigned id, IVar_004D3500* v); };
struct IPtr_004D3500 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual IProp_004D3500* GetProp(); };
struct ISrc_004D3500 { V16 V16 V4 V1 virtual bool Get(unsigned id, unsigned key, IPtr_004D3500** out); };
struct IOccW_004D3500 { V16 V16 V4 V4 V1 virtual unsigned GetX(); };
struct IMgrW_004D3500 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual IOccW_004D3500* Find(unsigned id); };
struct RZVarC_004D3500 { IVar_004D3500* Ctor(); };
extern IMgrW_004D3500* g_b43d08_004D3500;
unsigned __cdecl GetBuildingWealth_004D3500(IOccW_004D3500* occ);
bool __cdecl SetPerfMeter_004D3500(ISrc_004D3500* src, unsigned id, float v);
#pragma code_seg(".text$004D3500")
bool __cdecl SetOrGetRCIBuildingWealthLevel_004D3500(ISrc_004D3500* src, unsigned id, bool set, unsigned occId)
{
    // KEEP-WORSE the set flag check was dead code after the return
    if (set)
    {
    if (occId)
    {
        IOccW_004D3500* occ = g_b43d08_004D3500->Find(occId);
        if (occ)
        {
            unsigned w = GetBuildingWealth_004D3500(occ);
            unsigned x = occ->GetX();
            if (w)
            {
                float fw = (float)w;
                float a;
                a = 0.33333334f * fw;
                if (a > 1.0f)
                {
                    a = 1.0f;
                }
                float b = (float)x / fw;
                if (b > 1.0f)
                {
                    b = 1.0f;
                }
                IPtr_004D3500* p = 0;
                if (src->Get(id, 0xc12cea13, &p))
                {
                    Q4_004D3500 q = *p->GetProp()->GetQuad();
                    IVar_004D3500* v = 0;
                    if (p->GetProp()->GetVar(0x8adc29d4, &v))
                    {
                        q.a = *v->GetPtr();
                        v->Release();
                    }
                    else
                    {
                        void* m = operator new(0x14);
                        v = m ? ((RZVarC_004D3500*)m)->Ctor() : 0;
                        v->AddRef();
                        v->SetInt(q.a);
                        p->GetProp()->SetVar(0x8adc29d4, v);
                    }
                    int d = q.c - q.a;
                    q.a += (int)(d - a * d);
                    p->GetProp()->SetQuad(&q);
                }
                bool r = SetPerfMeter_004D3500(src, id, b);
                if (p)
                {
                    p->Release();
                }
                return r;
            }
        }
    }
    return SetPerfMeter_004D3500(src, id, 1.0f);
    }
    return true;
}
#pragma code_seg()





