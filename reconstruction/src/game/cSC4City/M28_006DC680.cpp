typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_006dadb0(int arg1, int _edx, int *arg2, unsigned int *arg3, unsigned int *arg4, unsigned int *arg5, unsigned char *arg6, int arg7);
void  FUN_006db060(int arg1, unsigned int arg2, int arg3, int arg4, int arg5);
unsigned int __fastcall FUN_006db090(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_006db2b0(int arg1, int _edx, unsigned int arg2, unsigned int arg3, int arg4, unsigned int arg5);
void  FUN_006db400(int arg1, int arg2, int *arg3);
void __fastcall FUN_006db440(unsigned int *arg1);
void __fastcall FUN_006dc360(int arg1, int _edx, unsigned short *arg2);
void  FUN_006dc6d0();
void  FUN_006dc6e0();
void  FUN_006dc6f0();
void  FUN_006dc700();
int __fastcall FUN_006dc710(int arg1);
extern unsigned char DAT_00b207e4;
extern unsigned char PTR_FUN_00ab21fc;
extern unsigned char PTR_FUN_00ab2214;
extern unsigned char PTR_FUN_00ab2228;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

unsigned int __fastcall FUN_006dadb0(int arg1, int _edx, int *arg2, unsigned int *arg3, unsigned int *arg4, unsigned int *arg5, unsigned char *arg6, int arg7);
void  FUN_006db060(int arg1, unsigned int arg2, int arg3, int arg4, int arg5);
unsigned int __fastcall FUN_006db090(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_006db2b0(int arg1, int _edx, unsigned int arg2, unsigned int arg3, int arg4, unsigned int arg5);
void  FUN_006db400(int arg1, int arg2, int *arg3);
void __fastcall FUN_006db440(unsigned int *arg1);
void __fastcall FUN_006dc360(int arg1, int _edx, unsigned short *arg2);
void  FUN_006dc6d0();
void  FUN_006dc6e0();
void  FUN_006dc6f0();
void  FUN_006dc700();

class cISC4HistoryWarehouse;
class cISC4FireProtectionSimulator;
class cISC4FlammabilitySimulator;
class cISC4OrdinanceSimulator;

class cSC4City_006DC680
{
public:
  cISC4HistoryWarehouse *GetHistoryWarehouse();
  cISC4FireProtectionSimulator *GetFireProtectionSimulator();
  cISC4FlammabilitySimulator *GetFlammabilitySimulator();
  cISC4OrdinanceSimulator *GetOrdinanceSimulator();

  char unknown_0x000[0x128];
  cISC4HistoryWarehouse *historyWarehouse;
  char unknown_0x12c[0x48];
  cISC4FireProtectionSimulator *fireProtectionSimulator;
  cISC4FlammabilitySimulator *flammabilitySimulator;
  char unknown_0x17c[0x10];
  cISC4OrdinanceSimulator *ordinanceSimulator;
};

#pragma code_seg(".text$006DC680")
cISC4HistoryWarehouse *cSC4City_006DC680::GetHistoryWarehouse()
{
  return historyWarehouse;
}

#pragma code_seg(".text$006DC690")
cISC4FireProtectionSimulator *cSC4City_006DC680::GetFireProtectionSimulator()
{
  return fireProtectionSimulator;
}

#pragma code_seg(".text$006DC6A0")
cISC4FlammabilitySimulator *cSC4City_006DC680::GetFlammabilitySimulator()
{
  return flammabilitySimulator;
}

#pragma code_seg(".text$006DC6B0")
cISC4OrdinanceSimulator *cSC4City_006DC680::GetOrdinanceSimulator()
{
  return ordinanceSimulator;
}

#pragma code_seg(".text$006DC710")
int __fastcall FUN_006dc710(int arg1)
{
  unsigned int *pu1;
  int i2;
  
  i2 = 0;
  for (pu1 = (unsigned int *)**(unsigned int **)(arg1 + 0xbc);
      pu1 != *(unsigned int **)(arg1 + 0xbc); pu1 = (unsigned int *)*pu1) {
    i2 = i2 + 1;
  }
  return i2;
}
#pragma code_seg()
