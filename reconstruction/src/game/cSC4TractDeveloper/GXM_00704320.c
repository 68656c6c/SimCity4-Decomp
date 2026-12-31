typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00703c50(unsigned int *param_1);
unsigned int __fastcall FUN_00704320(unsigned int self, int _edx, byte param_2);
void  FUN_00705550(int param_1, int param_2, unsigned int param_3);
void  FUN_007062d0(unsigned int *param_1, unsigned int *param_2, code *param_3);
void  FUN_00706340(unsigned int *param_1, int param_2, unsigned int param_3);
void  FUN_00706ea0(int param_1, int param_2, unsigned int param_3);
void  FUN_00706f40(unsigned int *param_1, unsigned int *param_2, unsigned int *param_3, unsigned int param_4, code *param_5);
uint FUN_005e5620();
uint FUN_00704a90();
uint FUN_00704af0();




/* mac: cSC4Simulator::SimulateAgents (mac 00169124, calls) */















/* mac: cSC4Simulator::OnTick (mac 0016928e, fp) */









/* mac: cSC4Simulator::cSC4Simulator (mac 00168806, fp) */



#pragma code_seg(".text$00704320")
unsigned int __fastcall FUN_00704320(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00703c50)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}
























/* mac: std::vector<std::vector<unsigned_long,std::allocator<unsigned_long>>,std::allocator<std::vector<unsigned_long,std::allocator<unsigned_long>>>>::operator[] (mac 0060a0d8, calls) */





















/* mac: cSC4TractDeveloper::GetLastFailedBuild (mac 000e708c, calls) */












/* mac: cSC4TractDeveloper::IsLotConfigurationCompatible (mac 000e75f6, fp) */



/* mac: cSC4TractDeveloper::PerformAggregation (mac 000e8864, fp) */









#pragma code_seg(".text$00706EA0")
void  FUN_00706ea0(int param_1, int param_2, unsigned int param_3)
{
  if (0x40 < (int)(param_2 - param_1 & 0xfffffffcU)) {
    ((uint (*)())FUN_007062d0)(param_1,param_1 + 0x40,param_3);
    FUN_00704a90(param_1 + 0x40,param_2,0,param_3);
    return;
  }
  ((uint (*)())FUN_007062d0)(param_1,param_2,param_3);
  return;
}



#pragma code_seg(".text$00706F40")
void  FUN_00706f40(unsigned int *param_1, unsigned int *param_2, unsigned int *param_3, unsigned int param_4, code *param_5)
{
  unsigned int uVar1;
  char cVar2;
  unsigned int *puVar3;
  
  ((uint (*)())FUN_00705550)(param_1,param_2,param_5,0,0);
  for (puVar3 = param_2; puVar3 < param_3; puVar3 = puVar3 + 1) {
    cVar2 = (*param_5)(*puVar3,*param_1);
    if (cVar2 != '\0') {
      uVar1 = *puVar3;
      *puVar3 = *param_1;
      FUN_00704af0(param_1,0,(int)param_2 - (int)param_1 >> 2,uVar1,param_5);
    }
  }
  ((uint (*)())FUN_00706340)(param_1,param_2,param_5);
  return;
}



/* mac: cSC4TractDeveloper::ReadSimulatorTunableValues (mac 000ebf4c, const) */



/* mac: cSC4TractDeveloper::CandidateLot::operator= (mac 0064e8d6, fp) */





