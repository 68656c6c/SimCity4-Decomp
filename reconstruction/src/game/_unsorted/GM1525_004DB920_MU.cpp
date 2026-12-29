//@@block 004DB920
#define V1_004DB920(a) virtual void a();
#define V4_004DB920(a) V1_004DB920(a##0) V1_004DB920(a##1) V1_004DB920(a##2) V1_004DB920(a##3)
struct D { V4_004DB920(a) V1_004DB920(v4) V1_004DB920(v5) V1_004DB920(v6) virtual void S1C(unsigned char a, unsigned char b, unsigned char c); };
extern D *DAT_00b43db0_004DB920;
struct C {
    char pad_0xad[0x40]; char f40;
    bool Q_005fb190_004DB920();
    void R_004db240_004DB920();
    bool F(unsigned key, unsigned fl);
};
#pragma code_seg(".text$004DB920")
bool C::F(unsigned key, unsigned fl)
{
    if (Q_005fb190_004DB920() && f40) {
        DAT_00b43db0_004DB920->S1C((unsigned char)((fl >> 2) & 1), (unsigned char)(~(unsigned char)fl & 1), (unsigned char)((fl >> 1) & 1));
        R_004db240_004DB920();
    }
    return false;
}
#pragma code_seg()





