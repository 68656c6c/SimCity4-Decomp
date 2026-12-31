void  ReadTuningParameters_0057D280();
int FUN_005fd480(...);
extern unsigned char DAT_00b0a1e8;
extern unsigned char DAT_00b0a1ec;
extern unsigned char DAT_00b43ca8;


#pragma code_seg(".text$0057D280")
struct I57D2 { virtual void a0(); virtual void a1(); virtual void Release(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual int Get7(); };
struct R57D2 { virtual void a0(); virtual void a1(); virtual void a2(); virtual bool Get(int *key, unsigned id, I57D2 **out, int a, int b); };
void  ReadTuningParameters_0057D280()
{
    I57D2 *pi3;
    int loc_c [3];
    int u2;
    loc_c[0] = 0x6534284a;
    loc_c[1] = 0x29b6c670;
    loc_c[2] = 0x4a38206d;
    if ((*(R57D2**)&DAT_00b43ca8)->Get(loc_c,0xa52160f5,&pi3,0,0)) {
        u2 = pi3->Get7();
        FUN_005fd480(u2,0xcadb6b3e,&DAT_00b0a1e8);
        FUN_005fd480(u2,0x2adb6b6d,&DAT_00b0a1ec);
        pi3->Release();
    }
}
#pragma code_seg()




