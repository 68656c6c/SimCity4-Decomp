//@@block 007D2B50
struct RSBits_007D2B50 {
  union { unsigned raw; struct {
    unsigned b0 : 1;
    unsigned b1 : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned b4 : 1;
    unsigned b5 : 1;
    unsigned b6 : 1;
    unsigned c : 3;
    unsigned d : 3;
    unsigned e : 4;
    unsigned f : 4;
    unsigned g : 4;
    unsigned h : 3;
    unsigned b28 : 1;
    unsigned i : 3;
  }; };
};
struct cSC4PackedRenderState_007D2B50 {
    RSBits_007D2B50 s;
    RSBits_007D2B50 m;
    cSC4PackedRenderState_007D2B50* PackRenderState(char a, char b, char c, char d, char e, int mode, char g, int h, int i, int j, int k, float l, int m, int n);
};
extern const float DAT_00abb4d4_007D2B50;
#pragma code_seg(".text$007D2B50")
cSC4PackedRenderState_007D2B50* cSC4PackedRenderState_007D2B50::PackRenderState(char a, char b, char c, char d, char e, int mode, char g, int h, int i, int j, int k, float l, int m, int n)
{
    s.raw = 0;
    this->m.raw = 0xffffffff;
    if (a) s.b0 = 1; else s.b0 = 0;
    if (b) s.b1 = 1; else s.b1 = 0;
    if (c) s.b2 = 1; else s.b2 = 0;
    if (d) s.b3 = 1; else s.b3 = 0;
    if (e) s.b4 = 1; else s.b4 = 0;
    if (mode < 2) {
        if (mode != 0) s.b5 = 1; else s.b5 = 0;
        s.b28 = 0;
    } else {
        s.b5 = 1;
        s.b28 = 1;
    }
    if (g) s.b6 = 1; else s.b6 = 0;
    if (h == -1) this->m.c = 0; else s.c = h;
    if (i == -1) this->m.e = 0; else s.e = i;
    if (j == -1) this->m.f = 0; else s.f = j;
    if (k == -1) this->m.d = 0; else s.d = k;
    if (l == -1.0f) {
        this->m.g = 0;
    } else {
        float t = l * 15.0f + DAT_00abb4d4_007D2B50;
        s.g = *(unsigned*)&t;
    }
    if (m == -1) this->m.h = 0; else s.h = m;
    if (n == -1) {
        this->m.i = 0;
        return this;
    }
    s.i = n;
    return this;
}
#pragma code_seg()









