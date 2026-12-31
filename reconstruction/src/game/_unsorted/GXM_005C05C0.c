typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
#define NAN(x) ((x)!=(x))
void __fastcall FUN_005c0550(unsigned int *param_1);
unsigned int __fastcall FUN_005c05c0(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
uint NAN;




























/* mac: cSC4SequenceEffect::ApplyEffect (mac 003e0b42, fp) */








































































#pragma code_seg(".text$005C05C0")
unsigned int __fastcall FUN_005c05c0(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_005c0550)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}








