typedef unsigned char byte;
typedef unsigned char undefined; typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef double float10;
undefined4 __fastcall FUN_006dc9c0(undefined4 arg1, int _edx, byte arg2);
undefined4  FUN_006df750();
undefined4  FUN_006e0050();
undefined1  FUN_006e0100();
undefined1 __fastcall FUN_006e0120(int arg1);
undefined4 __fastcall FUN_006e0130(int arg1);
float10 __fastcall FUN_006e0200(int arg1);
int FUN_005e5620(...);
int FUN_006dc730(...);
extern undefined DAT_00b49b60;

#pragma code_seg(".text$006DC9C0")
undefined4 __fastcall FUN_006dc9c0(undefined4 arg1, int _edx, byte arg2)
{
  FUN_006dc730();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$006DF750")
undefined4  FUN_006df750()
{
  return 0xc0b06e8;
}

#pragma code_seg(".text$006E0050")
undefined4  FUN_006e0050()
{
  return 0x6990c04f;
}

#pragma code_seg(".text$006E0100")
undefined1  FUN_006e0100()
{
  if (DAT_00b49b60 != '\0') {
    DAT_00b49b60 = '\0';
  }
  return 1;
}

#pragma code_seg(".text$006E0120")
undefined1 __fastcall FUN_006e0120(int arg1)
{
  return *(undefined1 *)(arg1 + 0xa4);
}

#pragma code_seg(".text$006E0130")
undefined4 __fastcall FUN_006e0130(int arg1)
{
  return *(undefined4 *)(arg1 + 0xa8);
}

#pragma code_seg(".text$006E0200")
float10 __fastcall FUN_006e0200(int arg1)
{
  return (float10)*(float *)(arg1 + 0x98);
}
#pragma code_seg()
