unsigned int __fastcall FUN_00801850(int arg1);
unsigned int __fastcall FUN_00801890(int arg1);
unsigned int __fastcall GetProperties(int arg1);
int __fastcall FUN_00801ad0(int arg1);
int __fastcall FUN_00801af0(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_00801b40(int arg1);
void __fastcall FUN_00801b80(int arg1, int _edx, char *arg2);
void __fastcall FUN_00801be0(int arg1, int _edx, int arg2);
void __fastcall FUN_00801e10(int arg1, int _edx, unsigned char *arg2);
void __fastcall FUN_00801e50(int arg1, int _edx, unsigned char *arg2);
int __fastcall FUN_00801ec0(int arg1, int _edx, int arg2);
void __fastcall FUN_00801f00(int arg1, int _edx, unsigned char *arg2);
void __fastcall FUN_00801f40(int arg1, int _edx, unsigned char *arg2);

#pragma code_seg(".text$00801850")
unsigned int __fastcall FUN_00801850(int arg1)
{
  return *(unsigned int *)(arg1 + -0x28);
}

#pragma code_seg(".text$00801890")
unsigned int __fastcall FUN_00801890(int arg1)
{
  return *(unsigned int *)(arg1 + -0x24);
}

#pragma code_seg(".text$008018E0")
unsigned int __fastcall GetProperties(int arg1)
{
  return *(unsigned int *)(arg1 + -0x1c);
}

#pragma code_seg(".text$00801AD0")
int __fastcall FUN_00801ad0(int arg1)
{
  return (*(int *)(arg1 + 8) - *(int *)(arg1 + 4)) / 0xc;
}

#pragma code_seg(".text$00801AF0")
int __fastcall FUN_00801af0(int arg1, int _edx, int arg2)
{
  return *(int *)(arg1 + 4) + arg2 * 0xc;
}

#pragma code_seg(".text$00801B40")
unsigned int __fastcall FUN_00801b40(int arg1)
{
  return *(unsigned int *)(arg1 + -0x7c);
}

#pragma code_seg(".text$00801B80")
void __fastcall FUN_00801b80(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + -0x70);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + -0x6c);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + -0x68);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + -100);
  *(unsigned int *)(arg2 + 0x14) = *(unsigned int *)(arg1 + -0x60);
  *(unsigned int *)(arg2 + 0x18) = *(unsigned int *)(arg1 + -0x5c);
  *(unsigned int *)(arg2 + 0x1c) = *(unsigned int *)(arg1 + -0x58);
  *(unsigned int *)(arg2 + 0x20) = *(unsigned int *)(arg1 + -0x54);
  *(unsigned int *)(arg2 + 0x24) = *(unsigned int *)(arg1 + -0x50);
  *(unsigned int *)(arg2 + 0x28) = *(unsigned int *)(arg1 + -0x4c);
  *(unsigned int *)(arg2 + 0x2c) = *(unsigned int *)(arg1 + -0x48);
  *(unsigned int *)(arg2 + 0x30) = *(unsigned int *)(arg1 + -0x44);
  *(unsigned int *)(arg2 + 0x34) = *(unsigned int *)(arg1 + -0x40);
  arg2[1] = *(char *)(arg1 + -0x73);
  return;
}

#pragma code_seg(".text$00801BE0")
void __fastcall FUN_00801be0(int arg1, int _edx, int arg2)
{
  *(char *)(arg1 + -0x74) = *(char *)(arg1 + -0x74) + '\x01';
  *(unsigned int *)(arg1 + -0x70) = *(unsigned int *)(arg2 + 4);
  *(unsigned int *)(arg1 + -0x6c) = *(unsigned int *)(arg2 + 8);
  *(unsigned int *)(arg1 + -0x68) = *(unsigned int *)(arg2 + 0xc);
  *(unsigned int *)(arg1 + -100) = *(unsigned int *)(arg2 + 0x10);
  *(unsigned int *)(arg1 + -0x60) = *(unsigned int *)(arg2 + 0x14);
  *(unsigned int *)(arg1 + -0x5c) = *(unsigned int *)(arg2 + 0x18);
  *(unsigned int *)(arg1 + -0x58) = *(unsigned int *)(arg2 + 0x1c);
  *(unsigned int *)(arg1 + -0x54) = *(unsigned int *)(arg2 + 0x20);
  *(unsigned int *)(arg1 + -0x50) = *(unsigned int *)(arg2 + 0x24);
  *(unsigned int *)(arg1 + -0x4c) = *(unsigned int *)(arg2 + 0x28);
  *(unsigned int *)(arg1 + -0x48) = *(unsigned int *)(arg2 + 0x2c);
  *(unsigned int *)(arg1 + -0x44) = *(unsigned int *)(arg2 + 0x30);
  *(unsigned int *)(arg1 + -0x40) = *(unsigned int *)(arg2 + 0x34);
  *(unsigned char *)(arg1 + -0x73) = *(unsigned char *)(arg2 + 1);
  return;
}

#pragma code_seg(".text$00801E10")
void __fastcall FUN_00801e10(int arg1, int _edx, unsigned char *arg2)
{
  *arg2 = *(unsigned char *)(arg1 + -0x18);
  arg2[1] = *(unsigned char *)(arg1 + -0x17);
  *(unsigned short *)(arg2 + 2) = *(unsigned short *)(arg1 + -0x16);
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + -0x14);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + -0x10);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + -0xc);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + -8);
  return;
}

#pragma code_seg(".text$00801E50")
void __fastcall FUN_00801e50(int arg1, int _edx, unsigned char *arg2)
{
  *(unsigned char *)(arg1 + -0x18) = *arg2;
  *(unsigned char *)(arg1 + -0x17) = arg2[1];
  *(unsigned short *)(arg1 + -0x16) = *(unsigned short *)(arg2 + 2);
  *(unsigned int *)(arg1 + -0x14) = *(unsigned int *)(arg2 + 4);
  *(unsigned int *)(arg1 + -0x10) = *(unsigned int *)(arg2 + 8);
  *(unsigned int *)(arg1 + -0xc) = *(unsigned int *)(arg2 + 0xc);
  *(unsigned int *)(arg1 + -8) = *(unsigned int *)(arg2 + 0x10);
  return;
}

#pragma code_seg(".text$00801EC0")
int __fastcall FUN_00801ec0(int arg1, int _edx, int arg2)
{
  return arg2 * 0x34 + *(int *)(arg1 + 0x10);
}

#pragma code_seg(".text$00801F00")
void __fastcall FUN_00801f00(int arg1, int _edx, unsigned char *arg2)
{
  *arg2 = *(unsigned char *)(arg1 + -0x24);
  arg2[1] = *(unsigned char *)(arg1 + -0x23);
  *(unsigned short *)(arg2 + 2) = *(unsigned short *)(arg1 + -0x22);
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + -0x20);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + -0x1c);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + -0x18);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + -0x14);
  return;
}

#pragma code_seg(".text$00801F40")
void __fastcall FUN_00801f40(int arg1, int _edx, unsigned char *arg2)
{
  *(unsigned char *)(arg1 + -0x24) = *arg2;
  *(unsigned char *)(arg1 + -0x23) = arg2[1];
  *(unsigned short *)(arg1 + -0x22) = *(unsigned short *)(arg2 + 2);
  *(unsigned int *)(arg1 + -0x20) = *(unsigned int *)(arg2 + 4);
  *(unsigned int *)(arg1 + -0x1c) = *(unsigned int *)(arg2 + 8);
  *(unsigned int *)(arg1 + -0x18) = *(unsigned int *)(arg2 + 0xc);
  *(unsigned int *)(arg1 + -0x14) = *(unsigned int *)(arg2 + 0x10);
  return;
}
#pragma code_seg()
