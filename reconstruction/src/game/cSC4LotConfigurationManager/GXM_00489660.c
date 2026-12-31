typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00489660(unsigned int *param_1);
void __fastcall FUN_00489790(int *param_1);
unsigned int * __fastcall FUN_004897a0(unsigned int *self, int _edx, byte param_2);
void  FUN_004899f0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
void  FUN_0048a100(uint *param_1, uint *param_2);
void  FUN_0048a460(int param_1, int param_2, unsigned int param_3);
void  FUN_0048a4b0(uint *param_1, uint *param_2, uint *param_3, unsigned int param_4, unsigned int param_5);
uint FUN_0047b810();
uint FUN_00489c90();
uint FUN_005e5620();
uint FUN_00611d00();
extern unsigned char PTR_FUN_00a8ec1c;

/* mac: cSC4WinLotConfigurationEditor::DoSetLotSizeUI (mac 003234d2, const) */



/* mac: cSC4WinLotConfigurationChooser::DoRequestEditLotConfiguration (mac 003237b6, const) */






/* mac: cGZWinGen::SetUserTarget (mac 001b20fa, vtable) */



/* mac: cSC4WinLotConfigurationEditor::DoEditAreaMenu (mac 00324406, vtable) */



/* mac: cGZWin::GetChildWindowFromIDRecursive (mac 0010d3be, vtable) */



/* mac: cGZWinGen::SetGutters (mac 001b22b8, vtable) */



#pragma code_seg(".text$00489660")
void __fastcall FUN_00489660(unsigned int *param_1)
{
  *param_1 = &PTR_FUN_00a8ec1c;
  return;
}






#pragma code_seg(".text$00489790")
void __fastcall FUN_00489790(int *param_1)
{
                    /* WARNING: Could not recover jumptable at 0x00489792. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 4))();
  return;
}



#pragma code_seg(".text$004897A0")
unsigned int * __fastcall FUN_004897a0(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a8ec1c;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






/* mac: cSC4LotConfigurationManager::Read (mac 0048e7e0, fp) */



/* mac: cSC4LotConfigurationManager::ReadLotConfiguration (mac 0048e87e, fp) */









/* mac: cSC4LotConfigurationManager::AddLotConfiguration (mac 0048e90e, fp) */
























#pragma code_seg(".text$0048A460")
void  FUN_0048a460(int param_1, int param_2, unsigned int param_3)
{
  if (0x40 < (int)(param_2 - param_1 & 0xfffffffcU)) {
    ((uint (*)())FUN_0048a100)(param_1,param_1 + 0x40,param_3);
    FUN_0047b810(param_1 + 0x40,param_2,0,param_3);
    return;
  }
  ((uint (*)())FUN_0048a100)(param_1,param_2,param_3);
  return;
}



#pragma code_seg(".text$0048A4B0")
void  FUN_0048a4b0(uint *param_1, uint *param_2, uint *param_3, unsigned int param_4, unsigned int param_5)
{
  uint uVar1;
  uint *puVar2;
  
  FUN_00489c90(param_1,param_2,param_5,0,0);
  for (puVar2 = param_2; puVar2 < param_3; puVar2 = puVar2 + 1) {
    uVar1 = *puVar2;
    if (uVar1 < *param_1) {
      *puVar2 = *param_1;
      ((uint (*)())FUN_004899f0)(param_1,0,(int)param_2 - (int)param_1 >> 2,uVar1,param_5);
    }
  }
  FUN_00611d00(param_1,param_2,param_5);
  return;
}




































/* mac: cSC4LotConfigurationManager::CreateGenericLotConfiguration (mac 0048fa18, fp) */


