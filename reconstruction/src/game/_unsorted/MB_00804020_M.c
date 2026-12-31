typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_00804020(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_00975428();
extern unsigned char PTR_FUN_00abd594;













/* mac: cS3DModelProcessor::SetModel (mac 00108d58, fp) */



/* mac: cS3DModelProcessor::LightModel (mac 0010881a, fp) */



#pragma code_seg(".text$00804020")
unsigned int * __fastcall FUN_00804020(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00abd594;
  FUN_00975428();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}










































/* mac: std::vector<cS3DMaterial,std::allocator<cS3DMaterial>>::resize (mac 007274ec, fp) */




































/* mac: cS3DResModel::GetModelFrame (mac 0034f662, const) */














