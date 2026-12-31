typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_0070c750(unsigned int *param_1);
unsigned int __fastcall FUN_0070ca80(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();

/* mac: cSC4TractDeveloper::CandidateLot::CandidateLot (mac 0064ea04, fp) */



/* mac: cSC4TractDeveloper::Init (mac 000ec22c, string) */






/* mac: cSC4TractDeveloper::IsLotSuitable (mac 000e8204, calls) */









/* mac: cSC4TractDeveloper::ListExistingLots (mac 000e7e74, fp) */






/* mac: cSC4TractDeveloper::Decline (mac 000e7c60, fp) */


















/* mac: cSC4TractDeveloper::RecordBuildAttempt (mac 000e8ae0, fp) */






/* mac: cSC4TractDeveloper::Build (mac 000e965a, fp) */







































#pragma code_seg(".text$0070CA80")
unsigned int __fastcall FUN_0070ca80(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_0070c750)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}





