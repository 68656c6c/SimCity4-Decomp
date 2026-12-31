typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_005fe910(unsigned int *param_1);
uint FUN_005fd6b0();
extern unsigned char PTR_FUN_00aa6c44;




/* mac: cSCPropertyHolder::GetPropertyList (mac 00031ed4, fp) */



/* mac: cSCPropertyHelp::GetPropertyValue (mac 00031d0c, fp) */





















#pragma code_seg(".text$005FE910")
unsigned int * __fastcall FUN_005fe910(unsigned int *param_1)
{
  int iVar1;
  
  *param_1 = &PTR_FUN_00aa6c44;
  iVar1 = FUN_005fd6b0();
  param_1[1] = iVar1;
  param_1[2] = 0;
  *(int *)(iVar1 + 4) = iVar1;
  *(unsigned int *)param_1[1] = ((unsigned int *)param_1[1])[1];
  return param_1;
}









/* mac: cSCPropertyHolder::HasProperty (mac 000327bc, vtable) */






/* mac: cSCPropertyHolder::RemoveProperty (mac 0003288c, vtable) */



/* mac: cSCExemplarPropertyHolder::HasProperty (mac 0003283e, fp) */



/* mac: cSCExemplarPropertyHolder::GetPropertyList (mac 000325ae, vtable) */



/* mac: cSCPropertyHolder::GetProperty (mac 00031968, vtable) */



/* mac: cSCExemplarPropertyHolder::EnumProperties (mac 00032936, vtable) */



/* mac: cSCPropertyHelp::GetPropertyValue (mac 000331b6, fp) */






/* mac: cSCPropertyHolder::~cSCPropertyHolder (mac 00032b9c, calls) */



/* mac: cSCPropertyHolder::CompactProperties (mac 00032c76, vtable) */












/* mac: cSCPropertyHolder::Read (mac 00033438, calls) */









/* mac: cSCPropertyHelp::GetPropertyValue (mac 00032f44, calls) */






/* mac: cSCPropertyHolder::AddProperty (mac 00033a76, vtable) */



/* mac: cSCPropertyHolder::AddProperty (mac 00033826, vtable) */



/* mac: cSCPropertyHolder::AddProperty (mac 00033704, vtable) */



/* mac: cSCPropertyHolder::AddProperty (mac 0003367a, vtable) */



/* mac: cSCPropertyHolder::AddProperty (mac 00032a78, vtable) */



/* mac: cSCPropertyHelp::GetPropertyValue (mac 00032e8e, calls) */






/* mac: cSCPropertyHelp::GetPropertyValue (mac 00033004, calls) */


