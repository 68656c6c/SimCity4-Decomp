//@@block 0076B500
void __cdecl G1326_Del_76B500_0076B500(void *p);
struct G1326Q_76B500_0076B500 { virtual void v0_0076B500(); virtual void v1_0076B500(); virtual void Rel(); };
struct G1326RP_76B500_0076B500 { G1326Q_76B500_0076B500 *p; __forceinline ~G1326RP_76B500_0076B500() { if (p) p->Rel(); } };
struct G1326RC_76B500_0076B500 {
    virtual void v0_0076B500(); virtual void v1_0076B500(); virtual void v2_0076B500(); virtual void v3(); virtual void v4(); virtual void v5_0076B500();
    virtual void V18_0076B500();
    G1326RP_76B500_0076B500 r4;
    int f8;
    unsigned cnt;
    ~G1326RC_76B500_0076B500() {}
    int Release();
};
#pragma code_seg(".text$0076B500")
int G1326RC_76B500_0076B500::Release()
{
    if (cnt > 1) return --cnt;
    V18_0076B500();
    this->G1326RC_76B500_0076B500::~G1326RC_76B500_0076B500();
    G1326_Del_76B500_0076B500(this);
    return 0;
}
#pragma code_seg()





