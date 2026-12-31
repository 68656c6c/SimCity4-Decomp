typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_00472e10(unsigned int *param_1);
unsigned int * __fastcall FUN_00472eb0(unsigned int *param_1);
unsigned int * __fastcall FUN_004730a0(unsigned int *self, int _edx, byte param_2);
unsigned int * __fastcall FUN_00473140(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_0087a693();
uint FUN_0087ad42();
uint FUN_0092e42d();
uint FUN_0092eb23();
extern unsigned char PTR_FUN_00a8c954;
extern unsigned char PTR_FUN_00a8c970;
extern unsigned char PTR_FUN_00a8cab0;
extern unsigned char PTR_FUN_00a8cac8;
extern unsigned char PTR_FUN_00a8cafc;







/* mac: cSC4Flame::Update (mac 00348d16, fp) */



/* mac: cSC4FireOccupant::cSC4FireOccupant (mac 00349870, fp) */
























/* mac: cSC4FireOccupant::Read (mac 00349948, fp) */






/* mac: cSC4FireOccupant::CreateFlames (mac 00349a60, fp) */



/* mac: cSC4FireOccupant::ViewUpdate (mac 00349664, calls) */



/* mac: cSC4FireOccupant::SetStage (mac 00349ec8, fp) */



/* mac: cSC4FloraOccupant::QueryInterface (mac 00094e5c, fp) */



/* mac: cSC4FloraOccupant::Read (mac 000950e8, fp) */



/* mac: cSC4FloraOccupant::cSC4FloraOccupant (mac 00094dbe, fp) */















#pragma code_seg(".text$00472E10")
unsigned int * __fastcall FUN_00472e10(unsigned int *param_1)
{
  FUN_0087ad42();
  *param_1 = &PTR_FUN_00a8c970;
  param_1[1] = &PTR_FUN_00a8c954;
  return param_1;
}



/* mac: cSC4MessageServer::cSC4MessageServer (mac 000290a8, calls) */



/* mac: cSC4MessageServer2::cSC4MessageServer2 (mac 0002912c, calls) */
#pragma code_seg(".text$00472EB0")
unsigned int * __fastcall FUN_00472eb0(unsigned int *param_1)
{
  FUN_0092eb23();
  *param_1 = &PTR_FUN_00a8cafc;
  param_1[1] = &PTR_FUN_00a8cac8;
  param_1[2] = &PTR_FUN_00a8cab0;
  return param_1;
}



#pragma code_seg(".text$004730A0")
unsigned int * __fastcall FUN_004730a0(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a8c970;
  self[1] = &PTR_FUN_00a8c954;
  FUN_0087a693();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






#pragma code_seg(".text$00473140")
unsigned int * __fastcall FUN_00473140(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a8cafc;
  self[1] = &PTR_FUN_00a8cac8;
  self[2] = &PTR_FUN_00a8cab0;
  FUN_0092e42d();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}


























