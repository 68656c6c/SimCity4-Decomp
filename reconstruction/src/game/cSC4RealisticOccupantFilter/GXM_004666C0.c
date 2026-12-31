typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_004666c0(unsigned int *param_1);
unsigned int * __fastcall FUN_00466920(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_005ea080();
extern unsigned char PTR_FUN_00a87fdc;
extern unsigned char PTR_FUN_00a87ff4;
extern unsigned char PTR_FUN_00a88004;
extern unsigned char PTR_FUN_00a8806c;
extern unsigned char PTR_FUN_00a88084;










/* mac: std::vector<float,std::allocator<float>>::operator[] (mac 00609f5c, calls) */















/* mac: std::vector<float,std::allocator<float>>::operator= (mac 006156da, calls) */
















































/* mac: std::vector<cISC4SimGrid<unsigned_char>*,std::allocator<cISC4SimGrid<unsigned_char>*>>::size (mac 0069931c, fp) */



/* mac: std::vector<unsigned_short,std::allocator<unsigned_short>>::size (mac 005efffc, calls) */



/* mac: std::vector<unsigned_short,std::allocator<unsigned_short>>::resize (mac 005f0838, calls) */












/* mac: cSC4RealisticOccupantFilter::cSC4RealisticOccupantFilter (mac 0061ee86, calls) */
#pragma code_seg(".text$004666C0")
unsigned int * __fastcall FUN_004666c0(unsigned int *param_1)
{
  FUN_005ea080();
  *(unsigned char *)(param_1 + 3) = 0;
  *(unsigned char *)((int)param_1 + 0xd) = 0;
  *(unsigned char *)((int)param_1 + 0xe) = 0;
  *param_1 = &PTR_FUN_00a88084;
  param_1[1] = &PTR_FUN_00a8806c;
  return param_1;
}



/* mac: cSC4DemolitionOccupantFilter::cSC4DemolitionOccupantFilter (mac 00632e6c, calls) */



#pragma code_seg(".text$00466920")
unsigned int * __fastcall FUN_00466920(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a88004;
  self[1] = &PTR_FUN_00a87ff4;
  self[2] = &PTR_FUN_00a87fdc;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}


