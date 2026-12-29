//@@block 004D3500
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Q4_004D3500 { int a, b, c, d; };
struct IVar_004D3500 { V1 virtual void AddRef(); virtual void Release(); V16 V4 V1 V1 V1 virtual void SetInt(int v); V16 V16 V4 V4 V4 V1 V1 virtual int* GetPtr(); };
struct IProp_004D3500 { V16 V16 V16 virtual Q4_004D3500* GetQuad(); V4 V1 virtual void SetQuad(Q4_004D3500* q); V16 V16 V16 V4 V4 V1 V1 virtual bool GetVar(unsigned id, IVar_004D3500** out); virtual void SetVar(unsigned id, IVar_004D3500* v); };
struct IPtr_004D3500 { V1 V1 virtual void Release(); virtual IProp_004D3500* GetProp(); };
struct ISrc_004D3500 { V16 V16 V4 V1 virtual bool Get(unsigned id, unsigned key, IPtr_004D3500** out); };
struct IOccW_004D3500 { V16 V16 V4 V4 V1 virtual unsigned GetX(); };
struct IMgrW_004D3500 { V4 V4 V4 V1 V1 virtual IOccW_004D3500* Find(unsigned id); };
struct RZVarC_004D3500 { IVar_004D3500* Ctor(); };
extern IMgrW_004D3500* g_b43d08_004D3500;
unsigned __cdecl GetBuildingWealth_004D3500(IOccW_004D3500* occ);
bool __cdecl SetPerfMeter_004D3500(ISrc_004D3500* src, unsigned id, float v);
void* __cdecl OpNew5e55e0_004D3500(unsigned n);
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
                        void* m = OpNew5e55e0_004D3500(0x14);
                        v = m ? ((RZVarC_004D3500*)m)->Ctor() : 0;
                        v->AddRef();
                        v->SetInt(q.a);
                        p->GetProp()->SetVar(0x8adc29d4, v);
                    }
                    int d = q.c - q.a;
                    q.a += (int)(d - a * d);
                    Q4_004D3500* a_87 = &q;
                    p->GetProp()->SetQuad(a_87);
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





