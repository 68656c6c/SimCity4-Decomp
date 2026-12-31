typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_0082ff00(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00ac17ac;





























































/* mac: cGZDrawContext::RasterizeCubicBezier (mac 0045f186, fp) */






/* mac: cGZDrawContext::RasterizeFillEllipse (mac 0045cfb0, fp) */






/* mac: cGZDrawContext::DirectFillTri (mac 0045cf60, fp) */



/* mac: cGZDrawContext::TesselateLineAdd (mac 0045e6a6, fp) */









/* mac: cGZDrawContext::TesselateLine (mac 0045e8fe, fp) */



/* mac: cGZDrawContext::DirectDrawCubicBezier (mac 0045f92c, fp) */






/* mac: cGZDrawContext::DirectFillEllipse (mac 0045ed98, fp) */









/* mac: cGZDrawContext::DirectDrawLine (mac 0045e992, fp) */









#pragma code_seg(".text$0082FF00")
unsigned int * __fastcall FUN_0082ff00(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00ac17ac;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}





