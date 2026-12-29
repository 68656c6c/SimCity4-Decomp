// flags: vc6pp
typedef unsigned int uint;
typedef unsigned int undefined4;
uint  FUN_00868c90(uint arg1);
int FUN_00869b50(...);
int FUN_0086a860(...);
undefined4  FUN_0086a970();

#pragma code_seg(".text$00868C90")
uint  FUN_00868c90(uint arg1)
{
  return arg1 & 0x3fff;
}

#pragma code_seg(".text$0086A970")
undefined4  FUN_0086a970()
{
  FUN_00869b50();
  FUN_0086a860();
  return 0;
}
#pragma code_seg()
