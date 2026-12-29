typedef unsigned char undefined1;
typedef unsigned int undefined4; typedef unsigned long long undefined8;
undefined1 __fastcall FUN_006aac70(int arg1);
undefined4 __fastcall FUN_006aaeb0(int arg1);
undefined8 __fastcall FUN_006aaec0(int arg1);
void __fastcall FUN_006aaed0(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
undefined8 __fastcall FUN_006aaef0(int arg1);
undefined8 __fastcall FUN_006aaf00(int arg1);
undefined1 __fastcall FUN_006aaf40(int arg1);
undefined4  FUN_006ac540();
undefined4  FUN_006acec0();
void __fastcall FUN_006acf70(int arg1);
int __fastcall FUN_006ada30(int arg1);
undefined4  FUN_006ae380();
int FUN_006f6a70(...);

#pragma code_seg(".text$006AAC70")
undefined1 __fastcall FUN_006aac70(int arg1)
{
  return *(undefined1 *)(arg1 + 0x48);
}

#pragma code_seg(".text$006AAEB0")
undefined4 __fastcall FUN_006aaeb0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x54);
}

#pragma code_seg(".text$006AAEC0")
undefined8 __fastcall FUN_006aaec0(int arg1)
{
  return *(undefined8 *)(arg1 + 0x30);
}

#pragma code_seg(".text$006AAED0")
void __fastcall FUN_006aaed0(int arg1, int _edx, undefined4 arg2, undefined4 arg3)
{
  *(undefined4 *)(arg1 + 0x30) = arg2;
  *(undefined4 *)(arg1 + 0x34) = arg3;
  return;
}

#pragma code_seg(".text$006AAEF0")
undefined8 __fastcall FUN_006aaef0(int arg1)
{
  return *(undefined8 *)(arg1 + 0x40);
}

#pragma code_seg(".text$006AAF00")
undefined8 __fastcall FUN_006aaf00(int arg1)
{
  return *(undefined8 *)(arg1 + 0x48);
}

#pragma code_seg(".text$006AAF40")
undefined1 __fastcall FUN_006aaf40(int arg1)
{
  return *(undefined1 *)(arg1 + 0x5c);
}

#pragma code_seg(".text$006AC540")
undefined4  FUN_006ac540()
{
  return 0x4c0ae114;
}

#pragma code_seg(".text$006ACEC0")
undefined4  FUN_006acec0()
{
  return 0x2990c05a;
}

#pragma code_seg(".text$006ACF70")
void __fastcall FUN_006acf70(int arg1)
{
  *(undefined4 *)(arg1 + 0x98) = 0x3f800000;
  FUN_006f6a70();
  return;
}

#pragma code_seg(".text$006ADA30")
int __fastcall FUN_006ada30(int arg1)
{
  undefined4 *pu1;
  int i2;
  
  i2 = 0;
  for (pu1 = (undefined4 *)**(undefined4 **)(arg1 + 0x88);
      pu1 != *(undefined4 **)(arg1 + 0x88); pu1 = (undefined4 *)*pu1) {
    i2 = i2 + 1;
  }
  return i2;
}

#pragma code_seg(".text$006AE380")
undefined4  FUN_006ae380()
{
  return 0xe990c045;
}
#pragma code_seg()
