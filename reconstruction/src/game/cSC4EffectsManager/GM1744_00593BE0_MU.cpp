//@@block 00593BE0
union G235U_00593BE0_00593BE0 { float f; int i; };
struct G235Svc_00593BE0_00593BE0 { char pad_0xad[0x1d4]; float v1d4; };
struct G235Svc2_00593BE0_00593BE0 { char pad_0xad[0x24]; G235Svc_00593BE0_00593BE0 *p; };
struct G235Svc3_00593BE0_00593BE0 { char pad_0xad[0x150]; float v150; };
extern G235Svc2_00593BE0_00593BE0 *DAT_00b43cc4_00593BE0;
extern G235Svc3_00593BE0_00593BE0 *DAT_00b43dd8_00593BE0;
struct Crv_593_00593BE0 {
    float *begin, *end;
    __forceinline float Eval(float t) const {
        int cnt = (end - begin) - 1;
        const float *v = begin;
        float res;
        if (cnt == 0) {
            res = *v;
        } else {
            float x = (float)(unsigned)cnt * t;
            G235U_00593BE0_00593BE0 u;
            u.f = (x - 0.5f) + 12582912.0f;
            int r = u.i - 0x4b400000;
            int r1 = r + 1;
            if (x == (float)r1) r = r1;
            float fr = x - (float)(unsigned)r;
            if (fr > 0.0f)
                res = (v[r + 1] - v[r]) * fr + v[r];
            else
                res = v[r];
        }
        return res;
    }
};
struct G235_00593BE0_00593BE0 {
    char pad_0xad[0xc80]; int c80, c84, c88, c8c; char pad_0xc90[0xcb4 - 0xc90];
    Crv_593_00593BE0 crv; char pad_0xcbc[0xcd0 - 0xcbc];
    float c_d0, c_d4;
    void F_00593b90_00593BE0();
    static const int &Max(const int &x, const int &y) { return (x < y) ? y : x; }
    void F(int n);
};
#pragma code_seg(".text$00593BE0")
void G235_00593BE0_00593BE0::F(int n)
{
    c80 = n;
    int a = n - c8c + 1;
    c88 = c84;
    int one = 1;
    c84 = Max(one, a);
    float t = (float)n * 0.25f;
    c_d0 = crv.Eval(t);

    c_d4 = DAT_00b43cc4_00593BE0->p->v1d4 * DAT_00b43dd8_00593BE0->v150;
    F_00593b90_00593BE0();
}
#pragma code_seg()




