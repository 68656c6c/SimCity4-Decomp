typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_005e95c0(unsigned int *param_1);
unsigned int * __fastcall FUN_005e9790(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00aa42b0;
extern unsigned char PTR_FUN_00aa42c8;


































/* mac: cSC4Occupant::QueryInterface (mac 00088e00, fp) */









/* mac: cSC4Occupant::SetVisibility (mac 0008907a, fp) */



/* mac: cSC4Occupant::SetFlag (mac 000890e0, fp) */









/* mac: cSC4Occupant::Read (mac 00089598, calls) */



/* mac: cSC4Occupant::PostOccupantMessage (mac 000893ca, fp) */



/* mac: cSC4Occupant::SetHighlight (mac 00088f56, fp) */



/* mac: cSC4Occupant::cSC4Occupant (mac 00089736, fp) */






/* mac: cSC4Occupant::IsOccupantGroup (mac 00089220, fp) */









#pragma code_seg(".text$005E95C0")
void __fastcall FUN_005e95c0(unsigned int *param_1)
{
  *param_1 = &PTR_FUN_00aa42c8;
  param_1[1] = &PTR_FUN_00aa42b0;
  return;
}









/* mac: cSC4DefaultOccupantFilter::IsPropertyHolderIncluded (mac 0007952a, fp) */



#pragma code_seg(".text$005E9790")
unsigned int * __fastcall FUN_005e9790(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00aa42c8;
  self[1] = &PTR_FUN_00aa42b0;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}




















