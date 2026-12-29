//@@block 00792F10
void __cdecl G1326_Del_792F10_00792F10(void *p);
struct G1326Q_792F10_00792F10 { virtual void v0_00792F10(); virtual void v1_00792F10(); virtual void Rel(); };
struct G1326RP_792F10_00792F10 { G1326Q_792F10_00792F10 *p; __forceinline ~G1326RP_792F10_00792F10() { if (p) p->Rel(); } };
struct G1326RC_792F10_00792F10 {
    virtual void v0_00792F10(); virtual void v1_00792F10(); virtual void v2_00792F10(); virtual void v3(); virtual void v4(); virtual void v5_00792F10();
    virtual void V18_00792F10();
    G1326RP_792F10_00792F10 r4;
    int f8;
    unsigned cnt;
    ~G1326RC_792F10_00792F10() {}
    int Release();
};
#pragma code_seg(".text$00792F10")
int G1326RC_792F10_00792F10::Release()
{
    if (cnt > 1) return --cnt;
    V18_00792F10();
    this->G1326RC_792F10_00792F10::~G1326RC_792F10_00792F10();
    G1326_Del_792F10_00792F10(this);
    return 0;
}
#pragma code_seg()





