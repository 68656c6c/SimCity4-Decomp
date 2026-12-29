//@@block 004C75F0
#define V4_004C75F0(p) virtual void p##a(); virtual void p##b(); virtual void p##c(); virtual void p##d();
#define V16_004C75F0(p) V4_004C75F0(p##a) V4_004C75F0(p##b) V4_004C75F0(p##c) V4_004C75F0(p##d)
struct I004C75F0_004C75F0 {
    V16_004C75F0(a) V4_004C75F0(b) V4_004C75F0(c) V4_004C75F0(d)
    virtual int S28(unsigned d);
    V4_004C75F0(e) virtual void f1(); virtual void f2(); virtual void f3_004C75F0();
    virtual float *S36(float *o);
};
extern I004C75F0_004C75F0 *DAT_00b43d98_004C75F0;
bool __cdecl H004C6BF0_004C75F0(int a, int b, int c);
#pragma code_seg(".text$004C75F0")
bool F004C75F0_004C75F0(int a, int b, char c, unsigned d)
{
if (c) { float f; { float t; f = *DAT_00b43d98_004C75F0->S36(&t); } return H004C6BF0_004C75F0(a, b, (int)((float)(unsigned)DAT_00b43d98_004C75F0->S28(d) * f)); } return true;
}
#pragma code_seg()
