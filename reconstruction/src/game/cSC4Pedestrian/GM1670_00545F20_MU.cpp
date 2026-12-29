//@@block 00545F20
struct V3_545_00545F20 { int a, b, c; };
struct Base_545_00545F20 { void ctor(int, V3_545_00545F20); };
struct Rand_545_00545F20 { int RandomSint32RangeUniform(int, int); };
extern Rand_545_00545F20 DAT_00b21d78_00545F20;
extern int DAT_00b21be0_00545F20;
extern int DAT_00b21be4_00545F20;
extern int DAT_00b228dc_00545F20;
extern void* PTR_00a9a718_00545F20; extern void* PTR_00a9a690_00545F20; extern void* PTR_00a9a674_00545F20;
extern void* PTR_00a9a610_00545F20; extern void* PTR_00a9a5f8_00545F20; extern void* PTR_00a9a5e8_00545F20;
struct Tw_545_00545F20 {
    float cur; float target; int a; int b;
    float GetCurrent_00545F20();
    __forceinline void SetTarget(float v) { if (v != target) { cur = GetCurrent_00545F20(); target = v; a = 0; b = 0; } }
};
struct Ped_545_00545F20 {
    void* vt0; void* vt4; void* vt8; void* vtc; char pad_0x10[0x10]; void* vt20; int p24; float m28; char pad_0x2c[0xc];
    void* vt38; char pad_0x3c[0x44]; float m80; char pad_0x84[0x11c]; Tw_545_00545F20 tw; char pad_0x1b0[0xa4];
    int m254; char m258; char pad_0x259[3]; int m25c; int m260; int m264; int m268; float m26c;
    Ped_545_00545F20* ctor(int a, V3_545_00545F20 v);
};
extern "C" const float DAT_00a9a3fc_00545F20;
#pragma code_seg(".text$00545F20")
Ped_545_00545F20* Ped_545_00545F20::ctor(int a, V3_545_00545F20 v)
{
    ((Base_545_00545F20*)this)->ctor(a, v);
    vt0 = &PTR_00a9a718_00545F20;
    vt4 = &PTR_00a9a690_00545F20;
    vt8 = &PTR_00a9a674_00545F20;
    vtc = &PTR_00a9a610_00545F20;
    vt20 = &PTR_00a9a5f8_00545F20;
    vt38 = &PTR_00a9a5e8_00545F20;
    m254 = 0;
    m258 = 0;
    m25c = DAT_00b228dc_00545F20;
    m260 = DAT_00b228dc_00545F20;
    m264 = DAT_00b228dc_00545F20;
    m268 = 0;
    m26c = 0.01f;
    *(int*)&m28 = 0x496e5783;
    float f = m80 = (float)DAT_00b21d78_00545F20.RandomSint32RangeUniform(DAT_00b21be0_00545F20, DAT_00b21be4_00545F20) * DAT_00a9a3fc_00545F20;
    tw.SetTarget(f);
    return this;
}
#pragma code_seg()


