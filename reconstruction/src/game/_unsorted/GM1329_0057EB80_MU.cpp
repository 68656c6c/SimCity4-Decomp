//@@block 0057EB80
struct G195_A_0057EB80_0057EB80 { virtual void d0_0057EB80(); virtual void d1_0057EB80(); virtual void d2_0057EB80(); virtual void d3_0057EB80(); virtual void d4_0057EB80(); virtual void d5_0057EB80(); virtual void Notify(void *p, int v); };
struct G195_C_0057EB80_0057EB80 { virtual void d0_0057EB80(); virtual void d1_0057EB80(); virtual void Release(); virtual void d3_0057EB80(); virtual void d4_0057EB80(); virtual void d5_0057EB80(); virtual void d6_0057EB80(); virtual void d7_0057EB80(); virtual void d8_0057EB80(); virtual void Stop(); virtual void d10_0057EB80(); virtual void d11_0057EB80(); virtual void d12_0057EB80(); virtual void d13_0057EB80(); virtual void Setp(void *p); };
struct G195_D2_0057EB80_0057EB80 { virtual void d0_0057EB80(); virtual void d1_0057EB80(); virtual void d2_0057EB80(); virtual void d3_0057EB80(); virtual void d4_0057EB80(); virtual void d5_0057EB80(); virtual void d6_0057EB80(); virtual void d7_0057EB80(); virtual void d8_0057EB80(); virtual void Off(void *p); };
struct G195_D_0057EB80_0057EB80 { virtual void v0_0057EB80(); virtual void v1_0057EB80(); virtual void Release(); char pad_0xad[4]; G195_D2_0057EB80_0057EB80 sub; };
G195_A_0057EB80_0057EB80 *G195_Get_00602600_0057EB80();
struct G1329B0_0057EB80_0057EB80 { virtual void a0_0057EB80(); int m4; };
struct G1329B8_0057EB80_0057EB80 { virtual bool Shutdown(); };
struct G1329BC_0057EB80_0057EB80 { virtual void c0_0057EB80(); };
struct G1329F_0057EB80_0057EB80 : G1329B0_0057EB80_0057EB80, G1329B8_0057EB80_0057EB80, G1329BC_0057EB80_0057EB80 {
    bool on;
    G195_C_0057EB80_0057EB80 *c;
    G195_D_0057EB80_0057EB80 *d;
    bool Shutdown();
};
#pragma code_seg(".text$0057EB80")
bool G1329F_0057EB80_0057EB80::Shutdown()
{
    if (on) {
        on = false;
        G195_A_0057EB80_0057EB80 *a = G195_Get_00602600_0057EB80();
        if (a) a->Notify((G1329BC_0057EB80_0057EB80 *)this, 0xff);
        if (c) {
            c->Stop();
            c->Setp((G1329B8_0057EB80_0057EB80 *)this);
            c->Release();
            c = 0;
        }
        d->sub.Off((G1329B8_0057EB80_0057EB80 *)this);
        if (d) {
            d->Release();
            d = 0;
        }
    }
    return true;
}
#pragma code_seg()

















