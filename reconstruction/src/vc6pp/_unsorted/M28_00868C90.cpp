// flags: vc6pp
typedef unsigned int uint;
uint  SNDAEMSI_getpatchnumber(uint arg1);
int FUN_00869b50(...);
int FUN_0086a860(...);
unsigned int  SNDDRV_directdestroy();

#pragma code_seg(".text$00868C90")
uint  SNDAEMSI_getpatchnumber(uint arg1)
{
  return arg1 & 0x3fff;
}

#pragma code_seg(".text$0086A970")
unsigned int  SNDDRV_directdestroy()
{
  FUN_00869b50();
  FUN_0086a860();
  return 0;
}
#pragma code_seg()
