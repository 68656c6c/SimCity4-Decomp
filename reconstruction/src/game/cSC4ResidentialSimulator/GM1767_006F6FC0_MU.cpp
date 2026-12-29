//@@block 006F6FC0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct WObj_006F6FC0 { V16 V4 V1 V1 virtual unsigned short Get(int a, int b); };
struct FObj_006F6FC0 { V16 V4 V1 V1 virtual float Get(int a, int b); };
#pragma code_seg(".text$006F6FC0")
float __stdcall FUN_006f6fc0_006F6FC0(FObj_006F6FC0 **a, WObj_006F6FC0 **b, int x, int y)
{
    WObj_006F6FC0 *b0, *b1, *b2;
    b2 = b[2];
    b1 = b[1];
    b0 = b[0];
    unsigned short s = b0->Get(x, y) + b1->Get(x, y) + b2->Get(x, y);
    if (s)
    {
        WObj_006F6FC0 *c2 = b[2];
        FObj_006F6FC0 *a2 = a[2];
        WObj_006F6FC0 *c1 = b[1];
        WObj_006F6FC0 *c0 = b[0];
        FObj_006F6FC0 *a1 = a[1];
        FObj_006F6FC0 *a0 = a[0];
        float r_ip39 = (float)c1->Get(x, y) * a1->Get(x, y) + ((float)c2->Get(x, y) * a2->Get(x, y));
        r_ip39 = (float)c0->Get(x, y) * a0->Get(x, y) + r_ip39;
        return r_ip39 / (int)s;
    }
    return 0.0f;
}
#pragma code_seg()


