void  ReadTuningParameters_0075DCE0();
int FUN_005fd3c0(...);
int FUN_005fd480(...);
int FUN_005fd4f0(...);
extern unsigned char DAT_00b0d758;
extern unsigned char DAT_00b0d75c;
extern unsigned char DAT_00b0d760;
extern unsigned char DAT_00b0d764;
extern unsigned char DAT_00b0d768;
extern unsigned char DAT_00b0d76c;
extern unsigned char DAT_00b0d770;
extern unsigned char DAT_00b0d774;
extern unsigned char DAT_00b0d778;
extern unsigned char DAT_00b0d77c;
extern unsigned char DAT_00b0d780;
extern unsigned char DAT_00b0d784;
extern unsigned char DAT_00b0d788;
extern unsigned char DAT_00b0d78c;
extern unsigned char DAT_00b0d790;
extern unsigned char DAT_00b0d794;
extern unsigned char DAT_00b43ca8;

struct I75O { virtual void a0(); virtual void a1(); virtual void Release(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual int Props(); };
struct I75M { virtual void a0(); virtual void a1(); virtual void vfn_0x8(); virtual bool Find(int *key, unsigned int id, I75O **out, int, int); };
#pragma code_seg(".text$0075DCE0")
void  ReadTuningParameters_0075DCE0()
{
    I75O *obj;
    int key[3];
    key[0] = 0x6534284a;
    key[1] = 0x88cd66e9;
    key[2] = 5;
    if ((*(I75M **)&DAT_00b43ca8)->Find(key, 0xa52160f5, &obj, 0, 0))
    {
        int u2 = obj->Props();
        FUN_005fd4f0(u2,0x69987e60,&DAT_00b0d758);
        FUN_005fd4f0(u2,0x69987e61,&DAT_00b0d75c);
        *(float *)&DAT_00b0d75c = *(float *)&DAT_00b0d75c * 1e-06f;
        FUN_005fd4f0(u2,0x69987e62,&DAT_00b0d760);
        FUN_005fd4f0(u2,0x69987e63,&DAT_00b0d764);
        FUN_005fd3c0(u2,0x69987e64,&DAT_00b0d768);
        FUN_005fd4f0(u2,0x69987e65,&DAT_00b0d76c);
        FUN_005fd4f0(u2,0x69987e66,&DAT_00b0d770);
        FUN_005fd4f0(u2,0x69987e67,&DAT_00b0d774);
        FUN_005fd4f0(u2,0x69987e68,&DAT_00b0d778);
        FUN_005fd4f0(u2,0x69987e69,&DAT_00b0d77c);
        FUN_005fd4f0(u2,0x69987e6a,&DAT_00b0d780);
        FUN_005fd480(u2,0x69987e6b,&DAT_00b0d784);
        FUN_005fd4f0(u2,0x69987e6c,&DAT_00b0d788);
        FUN_005fd480(u2,0x69987e6d,&DAT_00b0d78c);
        FUN_005fd4f0(u2,0x69987e6e,&DAT_00b0d790);
        FUN_005fd4f0(u2,0x69987e6f,&DAT_00b0d794);
        obj->Release();
    }
}
#pragma code_seg()






