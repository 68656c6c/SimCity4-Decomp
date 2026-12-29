//@@block 006B0220
typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __stdcall MakeDefaultStaticFloraData_006B0220(undefined4 *arg1);

















































#pragma code_seg(".text$006B0220")
void __stdcall MakeDefaultStaticFloraData_006B0220(undefined4 *arg1)
{
  int i1;
  int i2;
  undefined4 *pu3;
  
  arg1[4] = 0x44368000;
  arg1[5] = 0x44368000;
  arg1[0xb] = 0x3f000000;
  arg1[0xd] = 0x3f000000;
  *arg1 = 0;
  arg1[1] = 0;
  arg1[2] = 0;
  *(undefined1 *)(arg1 + 3) = 0;
  arg1[6] = 0x43b68000;
  arg1[7] = 0x40000000;
  arg1[8] = 0x43000000;
  arg1[9] = 0x44b68000;
  arg1[10] = 0x44c30000;
  arg1[0xc] = 0x3e99999a;
  arg1[0xe] = 0x3f800000;
  arg1[0xf] = 0x40800000;
  arg1[0x10] = 0x40400000;
  arg1[0x11] = 0x40400000;
  arg1[0x12] = 0;
  arg1[0x13] = 0;
  i2 = 0;
  unsigned char (*grid)[16] = (unsigned char (*)[16])(arg1 + 0x14);
  for (; i2 < 0x10; i2++) {
    for (i1 = 0; i1 < 0x10; i1++) {
      grid[i2][i1] = 0;
      if (i2 >= 5 && i2 <= 0xc && i1 >= 5 && i1 <= 0xc) {
        grid[i2][i1] = 0x99;
      }
    }
  }
  arg1[0x54] = 0;
  return;
}


































































































































