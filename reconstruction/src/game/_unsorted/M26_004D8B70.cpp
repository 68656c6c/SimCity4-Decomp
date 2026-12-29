typedef unsigned char undefined; typedef unsigned char undefined1;
undefined1  FUN_004d8b70();
extern undefined DAT_00b21924;

#pragma code_seg(".text$004D8B70")
undefined1  FUN_004d8b70()
{
  if (DAT_00b21924 != '\0') {
    DAT_00b21924 = '\0';
  }
  return 1;
}
#pragma code_seg()
