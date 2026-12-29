//@@block 006F8070
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
void * __cdecl FUN_009133da_006F8070(unsigned);
struct Msg712_006F8070 {
    V1 virtual void AddRef();
    virtual void Release();
    V1 V1 virtual void SetType(unsigned);
    V4 V1 virtual void SetA(int);
    V4 virtual void SetB(int);
    Msg712_006F8070 *FUN_009134d6();
};
struct Srv712_006F8070 { V1 V1 V1 virtual void Send(Msg712_006F8070 *); };
struct Curve712_006F8070 { float FUN_005f4250(float); char pad_0xad[0x10]; };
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
    void Post();
};
#pragma code_seg(".text$006F8070")
void Sim712_006F8070::Post()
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
                            Curve712_006F8070 * c_412 = c;
                            Curve712_006F8070 * c_227 = c_412;
                            {
                                int m = (int)(c_227->FUN_005f4250((float)(int)(i * 3 + 21)) * (float)A[i] * DAT_00a823a4_006F8070);
                                sum += m;
                                w = (int)((float)m * r[i] + w);
                            }
                        }
                    }
                    if (srv != 0)
                    {
                        void *mem = FUN_009133da_006F8070(0x2c);
                        void * c_395 = mem;
                        Msg712_006F8070 *p = c_395 != 0 ? ((Msg712_006F8070 *)c_395)->FUN_009134d6() : 0;
                        p->AddRef();
                        Msg712_006F8070 * c_378 = p;
                        c_378->SetType(0x89efa536);
                        c_378->SetA(id - 0x1f);
                        c_378->SetB(sum);
                        srv->Send(c_378);
                        c_378->Release();
                    }
                    avg = sum > 0 ? w / sum : 0;
                    if (srv != 0)
                    {
                        void *mem = FUN_009133da_006F8070(0x2c);
                        Msg712_006F8070 *p = mem != 0 ? ((Msg712_006F8070 *)mem)->FUN_009134d6() : 0;
                        Msg712_006F8070 * c_457 = p;
                        c_457->AddRef();
                        c_457->SetType(0x89efa536);
                        Msg712_006F8070 * c_325 = c_457;
                        c_325->SetA(id);
                        c_457->SetB(avg);
                        Srv712_006F8070 * c_437 = srv;
                        Srv712_006F8070 * c_294 = *(Srv712_006F8070 * *)&srv;
                        c_294->Send(c_457);
                        c_457->Release();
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


