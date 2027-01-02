// flags: vc6pp
unsigned int  FUN_0086daf0(unsigned char *arg1);
unsigned int  FUN_0086e730(int arg1);
unsigned int  FUN_0086e8b0(int arg1);

#pragma code_seg(".text$0086DAF0")
unsigned int  FUN_0086daf0(unsigned char *arg1)
{
  *(unsigned short *)(arg1 + 0xc) = 0x1000;
  *(unsigned short *)(arg1 + 0xe) = 0x1000;
  *(unsigned short *)(arg1 + 0x10) = 0x1000;
  arg1[2] = 0x3c;
  *(unsigned short *)(arg1 + 0x12) = 0;
  *(unsigned short *)(arg1 + 0x14) = 0xffff;
  *(unsigned short *)(arg1 + 0x16) = 0;
  arg1[3] = 0x7f;
  *arg1 = 0x7f;
  arg1[4] = 0x7f;
  arg1[1] = 0x40;
  arg1[5] = 0x7f;
  *(unsigned short *)(arg1 + 8) = 0;
  *(unsigned short *)(arg1 + 10) = 0;
  return 0;
}

#pragma code_seg(".text$0086E730")
unsigned int  FUN_0086e730(int arg1)
{
  return *(unsigned int *)(arg1 + 0x20);
}

#pragma code_seg(".text$0086E8B0")
unsigned int  FUN_0086e8b0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x28);
}
#pragma code_seg()
