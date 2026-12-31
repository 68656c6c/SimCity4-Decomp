unsigned char  FUN_004d8b70();
extern unsigned char DAT_00b21924;

#pragma code_seg(".text$004D8B70")
unsigned char  FUN_004d8b70()
{
  if (DAT_00b21924 != '\0') {
    DAT_00b21924 = '\0';
  }
  return 1;
}
#pragma code_seg()
