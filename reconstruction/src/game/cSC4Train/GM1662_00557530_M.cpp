typedef unsigned int uint;
typedef unsigned int uint32_t; typedef long int32_t;
typedef int code(...);
extern unsigned char DAT_00000010;
extern unsigned char DAT_00a9c330;
extern unsigned char DAT_00b0a0a0;
extern unsigned char DAT_00b21d0c;
extern unsigned char DAT_00b21d10;
extern unsigned char DAT_00b21d38;
extern unsigned char DAT_00b22964;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d3c;
extern unsigned char DAT_00b43da8;
extern unsigned char PTR_FUN_00a9bf3c;
extern unsigned char PTR_FUN_00a9bf4c;
extern unsigned char PTR_FUN_00a9bf60;
extern unsigned char PTR_FUN_00a9bfc4;
extern unsigned char PTR_FUN_00a9bfe0;
extern unsigned char PTR_FUN_00a9c068;
extern unsigned char PTR_FUN_00a9c364;
extern unsigned char PTR_FUN_00a9c374;
extern unsigned char PTR_FUN_00a9c388;
extern unsigned char PTR_FUN_00a9c3ec;
extern unsigned char PTR_FUN_00a9c408;
extern unsigned char PTR_FUN_00a9c490;
extern unsigned char PTR_FUN_00a9c808;
extern unsigned char PTR_FUN_00a9c818;
extern unsigned char PTR_FUN_00a9c830;
extern unsigned char PTR_FUN_00a9c894;
extern unsigned char PTR_FUN_00a9c8b0;
extern unsigned char PTR_FUN_00a9c938;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
#define VC0(o,n) ((V0*)(o))->s##n()

struct T921 { char Enter(int s); };
struct T921b { int Get(); };
#define W921D(n) virtual void d##n();
struct W921 { W921D(0) W921D(1) W921D(2) W921D(3) W921D(4) W921D(5) W921D(6) W921D(7) W921D(8) W921D(9)
  W921D(10) W921D(11) W921D(12) W921D(13) W921D(14) W921D(15) W921D(16) W921D(17) W921D(18) W921D(19)
  W921D(20) W921D(21) W921D(22) W921D(23) W921D(24) W921D(25) W921D(26) W921D(27) W921D(28) W921D(29)
  W921D(30) W921D(31) W921D(32) W921D(33) W921D(34) W921D(35) W921D(36) W921D(37) W921D(38) W921D(39)
  W921D(40) W921D(41) W921D(42) W921D(43) W921D(44) W921D(45) W921D(46) W921D(47) W921D(48) W921D(49)
  W921D(50) W921D(51) virtual void d52(int, int, int, int, int, int, int); };
struct tAutomataState_00557530
{
  char unknown_0x00[4];
  int id;
  char unknown_0x08[0x28];
  int unknown_0x30;
  float unknown_0x34;
};

class cSC4Train_00557530
{
public:
  unsigned char HandleEnterState(tAutomataState_00557530 *state);

  char unknown_0x000[0x2d0];
  int **unknown_0x2d0;
  int **unknown_0x2d4;
};

#pragma code_seg(".text$00557530")
unsigned char cSC4Train_00557530::HandleEnterState(tAutomataState_00557530 *state)
{
    int q;
    {
        int **p;
        {
            unsigned char r = reinterpret_cast<T921 *>(this)->Enter(reinterpret_cast<int>(state));
            if (state != 0)
            {
                if (state->id == 0x10 || state->id == 0x1e)
                {
                    p = unknown_0x2d0;
                    if (p != unknown_0x2d4)
                    {
                        do
                        {
                            {
                                int *o;
                                o = *p;
                                if (0 != o)
                                {
                                    long s = state->id;
                                    {
                                        if (VC0(o, 59) != s)
                                        {
                                            ((W921 *)o)->d52(s, 0, 0xbf800000, 0, 0, 0, 0);
                                        }
                                    }
                                }
                            }
                            int ** c_501;
                            c_501 = p;
                            p++;
                        }
                        while (p != unknown_0x2d4);
                    }
                }
                if (state->id != 0x10)
                {
                    unsigned char c_594;
                    c_594 = r;
                    unsigned char c_389 = c_594;
                    return c_389;
                }
                state->unknown_0x30 = 0;
                int g = VC0(this, 67);
                if (g != 0)
                {
                    {
                        int m = *(int *)(g + 100);
                        if (m != 0) q = m; else

                        {
                            int h = *(int *)(g + 0xc);
                            if (h == 0)
                            {
                                goto L1;
                            }
                            q = ((T921b *)h)->Get();
                        }
                        if (q != 0)
                        {
                            state->unknown_0x34 = *(float *)(q + 8);
                            {
                                return r;
                            }
                        }
                    }
                    L1:
                    state->unknown_0x34 = 1.0f;
                }
                {
                    unsigned char c_594 = r;
                    unsigned char c_389 = c_594;
                    return c_389;
                }
            }
            else
            {
                unsigned char c_389 = r;
                return c_389;
            }
        }
    }
}
#pragma code_seg()


