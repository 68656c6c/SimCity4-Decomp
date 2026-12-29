// flags: vc6pp
typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4;
undefined4  FUN_0086daf0(undefined1 *arg1);
undefined4  FUN_0086e730(int arg1);
undefined4  FUN_0086e8b0(int arg1);

#pragma code_seg(".text$0086DAF0")
undefined4  FUN_0086daf0(undefined1 *arg1)
{
  *(undefined2 *)(arg1 + 0xc) = 0x1000;
  *(undefined2 *)(arg1 + 0xe) = 0x1000;
  *(undefined2 *)(arg1 + 0x10) = 0x1000;
  arg1[2] = 0x3c;
  *(undefined2 *)(arg1 + 0x12) = 0;
  *(undefined2 *)(arg1 + 0x14) = 0xffff;
  *(undefined2 *)(arg1 + 0x16) = 0;
  arg1[3] = 0x7f;
  *arg1 = 0x7f;
  arg1[4] = 0x7f;
  arg1[1] = 0x40;
  arg1[5] = 0x7f;
  *(undefined2 *)(arg1 + 8) = 0;
  *(undefined2 *)(arg1 + 10) = 0;
  return 0;
}

#pragma code_seg(".text$0086E730")
undefined4  FUN_0086e730(int arg1)
{
  return *(undefined4 *)(arg1 + 0x20);
}

#pragma code_seg(".text$0086E8B0")
undefined4  FUN_0086e8b0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x28);
}
#pragma code_seg()
