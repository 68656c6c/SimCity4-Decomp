//@@block 00692210
typedef unsigned unsigned uint;
struct VecF_692_00692210 { void resize(uint n, const float &v); };
struct Key_692_00692210 { uint type; uint group; uint inst; };
struct PH_692_00692210;
struct Res_692_00692210 { virtual void v0_00692210() = 0; virtual void v1_00692210() = 0; virtual void Release() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5_00692210() = 0; virtual void v6_00692210() = 0; virtual PH_692_00692210 *GetPH() = 0; };
struct RM_692_00692210 { virtual void v0_00692210() = 0; virtual void v1_00692210() = 0; virtual void v2_00692210() = 0; virtual char GetRes(Key_692_00692210 *k, uint iid, Res_692_00692210 **pp, int a, int b) = 0; };
struct Curve_692_00692210 { char Set(Key_692_00692210 *k, uint id); };
extern RM_692_00692210 *DAT_00b43ca8_00692210;
extern float DAT_00b0d1b4_00692210;
extern float DAT_00b0d1b8_00692210;
extern float DAT_00b0d1bc_00692210;
extern float DAT_00b0d1c0_00692210;
char FUN_005ffd80_00692210(PH_692_00692210 *, uint, void *);
short FUN_005fd3c0_00692210(PH_692_00692210 *, uint, void *);
char FUN_005fd450_00692210(PH_692_00692210 *, uint, void *);
char FUN_005fd480_00692210(PH_692_00692210 *, uint, void *);
char FUN_005fd4b0_00692210(PH_692_00692210 *, uint, void *);
char FUN_005fd4f0_00692210(PH_692_00692210 *, uint, void *);
char FUN_005ffcc0_00692210(PH_692_00692210 *, uint, void *);
class cSC4BudgetSimulator_00692210
{
public:
  void ReadSimulatorTunableValues();

  char unknown_0x000[0x790];
  int unknown_0x790;
  char unknown_0x794[0x8];
  float unknown_0x79c;
  __int64 unknown_0x7a0;
  __int64 unknown_0x7a8;
  int unknown_0x7b0;
  char unknown_0x7b4[0x4];
  __int64 unknown_0x7b8;
  float unknown_0x7c0;
  int unknown_0x7c4;
  int unknown_0x7c8;
  int unknown_0x7cc;
  int unknown_0x7d0;
  int unknown_0x7d4;
  int unknown_0x7d8;
  char unknown_0x7dc[0x4];
  int unknown_0x7e0;
  int unknown_0x7e4;
  int unknown_0x7e8;
  int unknown_0x7ec;
  int unknown_0x7f0;
  int unknown_0x7f4;
  int unknown_0x7f8;
  char unknown_0x7fc[0x18];
  int unknown_0x814;
  char unknown_0x818[0x8];
  int unknown_0x820;
};

#pragma code_seg(".text$00692210")
void cSC4BudgetSimulator_00692210::ReadSimulatorTunableValues()
{
    float f;
    PH_692_00692210 *c_112;
    float *pf;
    char *c_35;
    Res_692_00692210 *res;
    char *c_34;
    PH_692_00692210 *c_115;
    unknown_0x79c = 25.0f;
    unknown_0x7a0 = -100000;
    unknown_0x7a8 = 1000;
    unknown_0x7b0 = 5;
    unknown_0x7b8 = 10000;
    unknown_0x7c0 = 0.085f;
    unknown_0x7c4 = 0x78;
    {
        f = 100000.0f;
        ((VecF_692_00692210 *)(&unknown_0x7f8))->resize(3, 1.0f);
        ((VecF_692_00692210 *)(&unknown_0x814))->resize(3, 100000.0f);
    }
    Key_692_00692210 key;
    key.type = 0x6534284a;
    key.group = 0xe7e2c2db;
    key.inst = 0xbff6824;
    {
        if (DAT_00b43ca8_00692210->GetRes(&key, 0xa52160f5, &res, 0, 0))
        {
            res = *(Res_692_00692210 * *)&res;
            PH_692_00692210 *ph = res->GetPH();
            FUN_005ffd80_00692210(ph,0x6a9c7718,&unknown_0x790);
            FUN_005fd4f0_00692210(ph,0x890e0a99,&unknown_0x79c);
            FUN_005fd4b0_00692210(ph,0x90e0a9f,&unknown_0x7a0);
            FUN_005fd4b0_00692210(ph,0x490e0aa6,&unknown_0x7a8);
            c_112 = ph;
            FUN_005fd450_00692210(c_112,0x90e0aac,&unknown_0x7b0);
            FUN_005fd4b0_00692210(ph,0x890e0ab4,&unknown_0x7b8);
            {
                pf = (float *)(&unknown_0x7c0);
                if (FUN_005fd4f0_00692210(ph,0x8a3fb98d,pf))
                {
                    *pf = *pf * 0.01f;
                }
            }
            FUN_005fd480_00692210(ph,0xa3fb9a8,&unknown_0x7c4);
            FUN_005fd4f0_00692210(ph,0x89170c6c,&DAT_00b0d1b4_00692210);
            FUN_005fd4f0_00692210(ph,0x9170c74,&DAT_00b0d1b8_00692210);
            FUN_005fd4f0_00692210(ph,0xc9170c78,&DAT_00b0d1bc_00692210);
            FUN_005fd3c0_00692210(ph,0x49170c7c,&DAT_00b0d1c0_00692210);
            {
                void * a_64 = &unknown_0x7c8;
                FUN_005fd4f0_00692210(ph,0xa9188ef5,a_64);
            }
            FUN_005fd4f0_00692210(ph,0xe918c920,&unknown_0x7cc);
            FUN_005fd4f0_00692210(ph,0x4918c925,&unknown_0x7d0);
            FUN_005fd4f0_00692210(ph,0xa918c929,&unknown_0x7d4);
            FUN_005fd4f0_00692210(ph,0x4918c92c,&unknown_0x7d8);
            FUN_005fd4f0_00692210(ph,0x4918c930,&unknown_0x7e4);
            FUN_005fd4f0_00692210(ph,0x8918c937,&unknown_0x7e0);
            FUN_005fd4f0_00692210(ph,0x4918c93a,&unknown_0x7e4);
            FUN_005fd4f0_00692210(ph,0x69a36e40,&unknown_0x7e8);
            c_115 = ph;
            FUN_005fd4f0_00692210(c_115,0xa918c942,&unknown_0x7ec);
            FUN_005fd4f0_00692210(c_115,0x8918c93e,&unknown_0x7f0);
            FUN_005fd4f0_00692210(c_115,0xa9a36e47,&unknown_0x7f4);
            FUN_005ffcc0_00692210(c_115,0x8a480df7,&unknown_0x7f8);
            FUN_005ffcc0_00692210(c_115,0xebff69e7,&unknown_0x814);
            FUN_005ffcc0_00692210(c_115,0xc032488,&unknown_0x820);
            c_35 = reinterpret_cast<char *>(this);
            c_34 = c_35;
            ((Curve_692_00692210 *)(c_34 + 0x804))->Set(&key, 0x4ac519b8);
            res->Release();
        }
    }
}
#pragma code_seg()
