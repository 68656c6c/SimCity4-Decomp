typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00810400(unsigned int *param_1);
unsigned int __fastcall FUN_00810580(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();



















/* mac: cSC4MadCowPlayerWin::StopMovie (mac 0044644c, calls) */









#pragma code_seg(".text$00810580")
unsigned int __fastcall FUN_00810580(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00810400)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}




























































/* mac: cRZURL::~cRZURL (mac 006a885a, fp) */


























