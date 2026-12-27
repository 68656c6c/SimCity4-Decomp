bool __cdecl A5_IsToggleKeySet_007B6380(int key);
#define V1(n) virtual void vfn_##n();
#define V8_007B6380(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7)
struct cWinBMPViewGVExtra_007B6380 {
    V8_007B6380(a) V8_007B6380(b) V8_007B6380(c) V8_007B6380(d) V8_007B6380(e) V8_007B6380(f) V8_007B6380(g) V8_007B6380(h) V8_007B6380(i) V8_007B6380(j) V8_007B6380(k) V8_007B6380(l) V8_007B6380(m) V8_007B6380(n) V8_007B6380(o) V8_007B6380(p) V8_007B6380(q) V8_007B6380(r) V8_007B6380(s)
    virtual void vfn_0x260_007B6380(bool fit);
    char pad_0x4[0x140 - 4];
    bool shouldFit;   // +0x140
    bool sizeIn;      // +0x141
    void SetShouldFitImageAtSizeIn(bool fit);
};
#pragma code_seg(".text$007B6380")
void cWinBMPViewGVExtra_007B6380::SetShouldFitImageAtSizeIn(bool fit)
{
    shouldFit = fit;
    if (sizeIn)
        vfn_0x260_007B6380(shouldFit);
    else if (A5_IsToggleKeySet_007B6380(0x91))
        vfn_0x260_007B6380(false);
    else
        vfn_0x260_007B6380(shouldFit);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
