typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int __fastcall FUN_005eb900(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_005eb920(unsigned int *param_1);
int __fastcall Release_005EC0A0(int param_1);
uint FUN_005e5620();
uint FUN_005ebcd0();
uint FUN_0090cf63();
extern unsigned char PTR_FUN_00aa42b0;
extern unsigned char PTR_FUN_00aa42c8;

/* mac: SC4GetOccupantViewLevel (mac 00079a36, fp) */









/* mac: cSC4OccupantFilter::cSC4OccupantFilter (mac 000799fe, calls) */





















/* mac: cSC4OccupantGroupOccupantFilter::cSC4OccupantGroupOccupantFilter (mac 0007b69c, fp) */


















/* mac: cSC4StringSpecificationOccupantFilter::BuildSpecification (mac 0007a3f2, string) */






#pragma code_seg(".text$005EB900")
unsigned int __fastcall FUN_005eb900(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_005eb920)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



#pragma code_seg(".text$005EB920")
void __fastcall FUN_005eb920(unsigned int *param_1)
{
  if (param_1[0xf] != 0) {
    FUN_0090cf63(param_1[0xf]);
  }
  if (param_1[0xc] != 0) {
    FUN_0090cf63(param_1[0xc]);
  }
  if (param_1[9] != 0) {
    FUN_0090cf63(param_1[9]);
  }
  *param_1 = &PTR_FUN_00aa42c8;
  param_1[1] = &PTR_FUN_00aa42b0;
  return;
}






/* mac: std::vector<cRZString,std::allocator<cRZString>>::vector (mac 0061e540, fp) */



/* mac: cSC4StringSpecificationOccupantFilter::cSC4StringSpecificationOccupantFilter (mac 0007b4ae, fp) */






/* mac: cSC43DPlaceableObject::QueryInterface (mac 000d5216, const) */












#pragma code_seg(".text$005EC0A0")
int __fastcall Release_005EC0A0(int param_1)
{
  short sVar1;
  
  if (1 < *(short *)(param_1 + 4)) {
    sVar1 = *(short *)(param_1 + 4) + -1;
    *(short *)(param_1 + 4) = sVar1;
    return (int)sVar1;
  }
  FUN_005ebcd0();
  return 0;
}



/* mac: cSC43DPlaceableObject::SetVisibility (mac 000d5584, fp) */



/* mac: cSC43DPlaceableObject::SetOverlaysVisible (mac 000d553c, fp) */
























/* mac: cSC4PropOccupant::QueryInterface (mac 00102708, fp) */


