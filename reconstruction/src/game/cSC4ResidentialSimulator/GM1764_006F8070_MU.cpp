void * __cdecl FUN_009133da_006F8070(unsigned);
struct Msg712_006F8070 {
    virtual void vfn_0x00(); virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetA(int);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void SetB(int);
    Msg712_006F8070 *FUN_009134d6();
};
struct Srv712_006F8070 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Send(Msg712_006F8070 *); };
struct Curve712_006F8070 { float FUN_005f4250(float); char unknown_0x00[0x10]; };
extern const float DAT_00a823a4_006F8070;
struct Sim712_006F8070 {
    char pad_u1[0x14];
    Srv712_006F8070 *srv;
    char pad_0x18[0xa4 - 0x18];
    int fa4, fa8;
    char pad_0xac[0x1c4 - 0xac];
    unsigned A[20];
    unsigned B[20];
    Curve712_006F8070 curves[9];
    char pad_0x2f4[0x348 - 0x2f4];
    unsigned __int64 total;
    void FUN_006f7d00_006F8070(unsigned, unsigned);
    void PostPopulationChange();
};
#pragma code_seg(".text$006F8070")
void Sim712_006F8070::PostPopulationChange()
{
    int avg;
    int n = fa8;
    unsigned a;
    fa4 = n;
    if (n)
        FUN_006f7d00_006F8070(0x2a5e7009, (unsigned)(total / n));
    else
        FUN_006f7d00_006F8070(0x2a5e7009, 0);
    {
        float r[20];
        unsigned i;
        for (i = 0; i < 20; i++)
        {
            if (A[i] > 0)
            {
                r[i] = (float)B[i] / (float)A[i];
            }
            else
            {
                r[i] = 0.0f;
            }
        }
        {
            unsigned id = 0xca545cca;
            {
                Curve712_006F8070 *c;
                c = curves;
                int k = 9;
                do
                {
                    int sum = 0;
                    long w = 0;
                    for (i = 0; i < 20; i++)
                    {
                        if (A[i] > 0)
                        {
                            {
                                int m = (int)(c->FUN_005f4250((float)(int)(i * 3 + 21)) * (float)A[i] * DAT_00a823a4_006F8070);
                                sum += m;
                                w = (int)((float)m * r[i] + w);
                            }
                        }
                    }
                    if (srv != 0)
                    {
                        void *mem = FUN_009133da_006F8070(0x2c);
                        Msg712_006F8070 *p = mem != 0 ? ((Msg712_006F8070 *)mem)->FUN_009134d6() : 0;
                        p->AddRef();
                        p->SetType(0x89efa536);
                        p->SetA(id - 0x1f);
                        p->SetB(sum);
                        srv->Send(p);
                        p->Release();
                    }
                    avg = sum > 0 ? w / sum : 0;
                    if (srv != 0)
                    {
                        void *mem = FUN_009133da_006F8070(0x2c);
                        Msg712_006F8070 *p = mem != 0 ? ((Msg712_006F8070 *)mem)->FUN_009134d6() : 0;
                        p->AddRef();
                        p->SetType(0x89efa536);
                        p->SetA(id);
                        p->SetB(avg);
                        Srv712_006F8070 * c_437 = srv;
                        (*(Srv712_006F8070 * *)&srv)->Send(p);
                        p->Release();
                    }
                    c++;
                    id++;
                    k--;
                }
                while (k != 0);
            }
        }
    }
}
#pragma code_seg()


