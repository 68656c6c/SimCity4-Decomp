typedef unsigned int uint; typedef unsigned char byte;
unsigned int __fastcall FUN_006013d0(unsigned int arg1, int _edx, byte arg2);
void __fastcall FUN_006026d0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_006026f0(int arg1, int _edx, unsigned int *arg2);
void __fastcall SetResKey(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
void __fastcall GetKey(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_00602f90(int arg1, int _edx, unsigned int *arg2);
unsigned int __fastcall FUN_00603cd0(unsigned int arg1, int _edx, byte arg2);
void  Bit1_PixelSet(int arg1, int arg2, int arg3, int arg4);
void  GetNearestPowerOfTwo(int arg1);
unsigned int  FUN_00604bb0();
bool __fastcall HasNetworkFlag(int arg1, int _edx, uint arg2);
bool __fastcall HasAnyNetworkFlag(int arg1, int _edx, uint arg2);
unsigned char __fastcall GetRotationAndFlip(int arg1);
void __fastcall SetCostOfDemolition(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  FUN_00604e50();
int FUN_00600f30(...);
int FUN_006039c0(...);

#pragma code_seg(".text$006013D0")
unsigned int __fastcall FUN_006013d0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00600f30();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$006026D0")
void __fastcall FUN_006026d0(int arg1, int _edx, unsigned int *arg2)
{
  *arg2 = *(unsigned int *)(arg1 + 8);
  arg2[1] = *(unsigned int *)(arg1 + 0xc);
  arg2[2] = *(unsigned int *)(arg1 + 0x10);
  return;
}

#pragma code_seg(".text$006026F0")
void __fastcall FUN_006026f0(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 8) = *arg2;
  *(unsigned int *)(arg1 + 0xc) = arg2[1];
  *(unsigned int *)(arg1 + 0x10) = arg2[2];
  return;
}

#pragma code_seg(".text$00602710")
void __fastcall SetResKey(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4)
{
  *(unsigned int *)(arg1 + 8) = arg2;
  *(unsigned int *)(arg1 + 0xc) = arg3;
  *(unsigned int *)(arg1 + 0x10) = arg4;
  return;
}

#pragma code_seg(".text$00602F70")
void __fastcall GetKey(int arg1, int _edx, unsigned int *arg2)
{
  *arg2 = *(unsigned int *)(arg1 + 0x14);
  arg2[1] = *(unsigned int *)(arg1 + 0x18);
  arg2[2] = *(unsigned int *)(arg1 + 0x1c);
  return;
}

#pragma code_seg(".text$00602F90")
void __fastcall FUN_00602f90(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x14) = *arg2;
  *(unsigned int *)(arg1 + 0x18) = arg2[1];
  *(unsigned int *)(arg1 + 0x1c) = arg2[2];
  return;
}

#pragma code_seg(".text$00603CD0")
unsigned int __fastcall FUN_00603cd0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_006039c0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00603DA0")
void  Bit1_PixelSet(int arg1, int arg2, int arg3, int arg4)
{
  uint *pu1;
  
  pu1 = (uint *)(arg1 + (arg2 * arg4 + arg3 >> 5) * 4);
  *pu1 = *pu1 | 1 << ((byte)arg3 & 0x1f);
  return;
}

#pragma code_seg(".text$006046B0")
void  GetNearestPowerOfTwo(int arg1)
{
  int i1;
  
  i1 = 1;
  if (1 < arg1) {
    do {
      i1 = i1 * 2;
    } while (i1 < arg1);
  }
  return;
}

#pragma code_seg(".text$00604BB0")
unsigned int  FUN_00604bb0()
{
  return 0x49cc1bcd;
}

#pragma code_seg(".text$00604D10")
bool __fastcall HasNetworkFlag(int arg1, int _edx, uint arg2)
{
  return (*(uint *)(arg1 + 0x13c) & arg2) == arg2;
}

#pragma code_seg(".text$00604D30")
bool __fastcall HasAnyNetworkFlag(int arg1, int _edx, uint arg2)
{
  return (*(uint *)(arg1 + 0x13c) & arg2) != 0;
}

#pragma code_seg(".text$00604DE0")
unsigned char __fastcall GetRotationAndFlip(int arg1)
{
  return *(unsigned char *)(arg1 + 0x104);
}

#pragma code_seg(".text$00604E20")
void __fastcall SetCostOfDemolition(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
  *(unsigned int *)(arg1 + 0x170) = arg2;
  *(unsigned int *)(arg1 + 0x174) = arg3;
  return;
}

#pragma code_seg(".text$00604E50")
unsigned int  FUN_00604e50()
{
  return 0x49c1a034;
}
#pragma code_seg()
