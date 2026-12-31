struct Q15_005B3CF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void A(char*); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual char* Next(); virtual void B(char*); };
struct Src15_005B3CF0 { char unknown_0x00[0x88]; float* val; };
struct T15_005B3CF0 {
    int x0; Q15_005B3CF0 q; char pad_u1[0x10]; int last; char pad_0x1c[8]; Src15_005B3CF0* src; char pad_0x28[0x120 - 0x28];
    double acc; unsigned cnt; int p12c; double rate;
    void F(float dt);
};
#pragma code_seg(".text$005B3CF0")
void T15_005B3CF0::F(float dt)
{
    double v = dt * rate + acc;
    acc = v;
    if (!(v <= (double)cnt))
    {
        dt = (float)(*src->val);
        float t = (dt + 0.5f) + 12582912.0f;
        int i = *(int*)&t - 0x4b400000;
        int j = i - 1;
        if (dt == (float)j)
        {
            i = j;
        }
        int n = i - last;
        if (n)
        {
            {
                Q15_005B3CF0 *pq = &q;
                int k_2 = n;
                do
                {
                    char* p = pq->Next();
                    if (p)
                    {
                        if (*p)
                        {
                            pq->A(p);
                        }
                        else
                        {
                            pq->B(p);
                        }
                    }
                }
                while (--k_2);
            }
        }
    }
}
#pragma code_seg()


