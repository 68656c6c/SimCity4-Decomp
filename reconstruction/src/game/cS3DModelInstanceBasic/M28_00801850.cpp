typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_00801850(int arg1);
undefined4 __fastcall FUN_00801890(int arg1);
undefined4 __fastcall FUN_008018e0(int arg1);
int __fastcall FUN_00801ad0(int arg1);
int __fastcall FUN_00801af0(int arg1, int _edx, int arg2);
undefined4 __fastcall FUN_00801b40(int arg1);
void __fastcall FUN_00801b80(int arg1, int _edx, char *arg2);
void __fastcall FUN_00801be0(int arg1, int _edx, int arg2);
void __fastcall FUN_00801e10(int arg1, int _edx, undefined1 *arg2);
void __fastcall FUN_00801e50(int arg1, int _edx, undefined1 *arg2);
int __fastcall FUN_00801ec0(int arg1, int _edx, int arg2);
void __fastcall FUN_00801f00(int arg1, int _edx, undefined1 *arg2);
void __fastcall FUN_00801f40(int arg1, int _edx, undefined1 *arg2);

#pragma code_seg(".text$00801850")
undefined4 __fastcall FUN_00801850(int arg1)
{
  return *(undefined4 *)(arg1 + -0x28);
}

#pragma code_seg(".text$00801890")
undefined4 __fastcall FUN_00801890(int arg1)
{
  return *(undefined4 *)(arg1 + -0x24);
}

#pragma code_seg(".text$008018E0")
undefined4 __fastcall FUN_008018e0(int arg1)
{
  return *(undefined4 *)(arg1 + -0x1c);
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
undefined4 __fastcall FUN_00801b40(int arg1)
{
  return *(undefined4 *)(arg1 + -0x7c);
}

#pragma code_seg(".text$00801B80")
void __fastcall FUN_00801b80(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + -0x70);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + -0x6c);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + -0x68);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + -100);
  *(undefined4 *)(arg2 + 0x14) = *(undefined4 *)(arg1 + -0x60);
  *(undefined4 *)(arg2 + 0x18) = *(undefined4 *)(arg1 + -0x5c);
  *(undefined4 *)(arg2 + 0x1c) = *(undefined4 *)(arg1 + -0x58);
  *(undefined4 *)(arg2 + 0x20) = *(undefined4 *)(arg1 + -0x54);
  *(undefined4 *)(arg2 + 0x24) = *(undefined4 *)(arg1 + -0x50);
  *(undefined4 *)(arg2 + 0x28) = *(undefined4 *)(arg1 + -0x4c);
  *(undefined4 *)(arg2 + 0x2c) = *(undefined4 *)(arg1 + -0x48);
  *(undefined4 *)(arg2 + 0x30) = *(undefined4 *)(arg1 + -0x44);
  *(undefined4 *)(arg2 + 0x34) = *(undefined4 *)(arg1 + -0x40);
  arg2[1] = *(char *)(arg1 + -0x73);
  return;
}

#pragma code_seg(".text$00801BE0")
void __fastcall FUN_00801be0(int arg1, int _edx, int arg2)
{
  *(char *)(arg1 + -0x74) = *(char *)(arg1 + -0x74) + '\x01';
  *(undefined4 *)(arg1 + -0x70) = *(undefined4 *)(arg2 + 4);
  *(undefined4 *)(arg1 + -0x6c) = *(undefined4 *)(arg2 + 8);
  *(undefined4 *)(arg1 + -0x68) = *(undefined4 *)(arg2 + 0xc);
  *(undefined4 *)(arg1 + -100) = *(undefined4 *)(arg2 + 0x10);
  *(undefined4 *)(arg1 + -0x60) = *(undefined4 *)(arg2 + 0x14);
  *(undefined4 *)(arg1 + -0x5c) = *(undefined4 *)(arg2 + 0x18);
  *(undefined4 *)(arg1 + -0x58) = *(undefined4 *)(arg2 + 0x1c);
  *(undefined4 *)(arg1 + -0x54) = *(undefined4 *)(arg2 + 0x20);
  *(undefined4 *)(arg1 + -0x50) = *(undefined4 *)(arg2 + 0x24);
  *(undefined4 *)(arg1 + -0x4c) = *(undefined4 *)(arg2 + 0x28);
  *(undefined4 *)(arg1 + -0x48) = *(undefined4 *)(arg2 + 0x2c);
  *(undefined4 *)(arg1 + -0x44) = *(undefined4 *)(arg2 + 0x30);
  *(undefined4 *)(arg1 + -0x40) = *(undefined4 *)(arg2 + 0x34);
  *(undefined1 *)(arg1 + -0x73) = *(undefined1 *)(arg2 + 1);
  return;
}

#pragma code_seg(".text$00801E10")
void __fastcall FUN_00801e10(int arg1, int _edx, undefined1 *arg2)
{
  *arg2 = *(undefined1 *)(arg1 + -0x18);
  arg2[1] = *(undefined1 *)(arg1 + -0x17);
  *(undefined2 *)(arg2 + 2) = *(undefined2 *)(arg1 + -0x16);
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + -0x14);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + -0x10);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + -0xc);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + -8);
  return;
}

#pragma code_seg(".text$00801E50")
void __fastcall FUN_00801e50(int arg1, int _edx, undefined1 *arg2)
{
  *(undefined1 *)(arg1 + -0x18) = *arg2;
  *(undefined1 *)(arg1 + -0x17) = arg2[1];
  *(undefined2 *)(arg1 + -0x16) = *(undefined2 *)(arg2 + 2);
  *(undefined4 *)(arg1 + -0x14) = *(undefined4 *)(arg2 + 4);
  *(undefined4 *)(arg1 + -0x10) = *(undefined4 *)(arg2 + 8);
  *(undefined4 *)(arg1 + -0xc) = *(undefined4 *)(arg2 + 0xc);
  *(undefined4 *)(arg1 + -8) = *(undefined4 *)(arg2 + 0x10);
  return;
}

#pragma code_seg(".text$00801EC0")
int __fastcall FUN_00801ec0(int arg1, int _edx, int arg2)
{
  return arg2 * 0x34 + *(int *)(arg1 + 0x10);
}

#pragma code_seg(".text$00801F00")
void __fastcall FUN_00801f00(int arg1, int _edx, undefined1 *arg2)
{
  *arg2 = *(undefined1 *)(arg1 + -0x24);
  arg2[1] = *(undefined1 *)(arg1 + -0x23);
  *(undefined2 *)(arg2 + 2) = *(undefined2 *)(arg1 + -0x22);
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + -0x20);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + -0x1c);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + -0x18);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + -0x14);
  return;
}

#pragma code_seg(".text$00801F40")
void __fastcall FUN_00801f40(int arg1, int _edx, undefined1 *arg2)
{
  *(undefined1 *)(arg1 + -0x24) = *arg2;
  *(undefined1 *)(arg1 + -0x23) = arg2[1];
  *(undefined2 *)(arg1 + -0x22) = *(undefined2 *)(arg2 + 2);
  *(undefined4 *)(arg1 + -0x20) = *(undefined4 *)(arg2 + 4);
  *(undefined4 *)(arg1 + -0x1c) = *(undefined4 *)(arg2 + 8);
  *(undefined4 *)(arg1 + -0x18) = *(undefined4 *)(arg2 + 0xc);
  *(undefined4 *)(arg1 + -0x14) = *(undefined4 *)(arg2 + 0x10);
  return;
}
#pragma code_seg()
