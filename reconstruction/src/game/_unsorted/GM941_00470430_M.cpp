char *  FUN_00470430(int arg1, int arg2, char *arg3);




















































#pragma code_seg(".text$00470430")
char *  FUN_00470430(int arg1, int arg2, char *arg3)
{
  char *pc1;
  unsigned int *pu2;
  int i3;
  int i4;
  
  i3 = (arg2 - arg1) / 0x38;
  if (i3 >= 4) {
    i4 = (i3 - 4U >> 2) + 1;
    pu2 = (unsigned int *)(arg1 + 0x18);
    arg1 = arg1 + i4 * 0xe0;
    pc1 = arg3 + 0x18;
    i3 = i3 + i4 * -4;
    do {
      *arg3 = *arg3 + '\x01';
      *(unsigned int *)(pc1 + -0x14) = pu2[-5];
      *(unsigned int *)(pc1 + -0x10) = pu2[-4];
      *(unsigned int *)(pc1 + -0xc) = pu2[-3];
      *(unsigned int *)(pc1 + -8) = pu2[-2];
      *(unsigned int *)(pc1 + -4) = pu2[-1];
      *(unsigned int *)pc1 = *pu2;
      *(unsigned int *)(pc1 + 4) = pu2[1];
      *(unsigned int *)(pc1 + 8) = pu2[2];
      *(unsigned int *)(pc1 + 0xc) = pu2[3];
      *(unsigned int *)(pc1 + 0x10) = pu2[4];
      *(unsigned int *)(pc1 + 0x14) = pu2[5];
      *(unsigned int *)(pc1 + 0x18) = pu2[6];
      *(unsigned int *)(pc1 + 0x1c) = pu2[7];
      pc1[-0x17] = *(char *)((int)pu2 + -0x17);
      pc1[0x20] = pc1[0x20] + '\x01';
      *(unsigned int *)(pc1 + 0x24) = pu2[9];
      *(unsigned int *)(pc1 + 0x28) = pu2[10];
      *(unsigned int *)(pc1 + 0x2c) = pu2[0xb];
      *(unsigned int *)(pc1 + 0x30) = pu2[0xc];
      *(unsigned int *)(pc1 + 0x34) = pu2[0xd];
      *(unsigned int *)(pc1 + 0x38) = pu2[0xe];
      *(unsigned int *)(pc1 + 0x3c) = pu2[0xf];
      *(unsigned int *)(pc1 + 0x40) = pu2[0x10];
      *(unsigned int *)(pc1 + 0x44) = pu2[0x11];
      *(unsigned int *)(pc1 + 0x48) = pu2[0x12];
      *(unsigned int *)(pc1 + 0x4c) = pu2[0x13];
      *(unsigned int *)(pc1 + 0x50) = pu2[0x14];
      *(unsigned int *)(pc1 + 0x54) = pu2[0x15];
      pc1[0x21] = *(char *)((int)pu2 + 0x21);
      pc1[0x58] = pc1[0x58] + '\x01';
      *(unsigned int *)(pc1 + 0x5c) = pu2[0x17];
      *(unsigned int *)(pc1 + 0x60) = pu2[0x18];
      *(unsigned int *)(pc1 + 100) = pu2[0x19];
      *(unsigned int *)(pc1 + 0x68) = pu2[0x1a];
      *(unsigned int *)(pc1 + 0x6c) = pu2[0x1b];
      *(unsigned int *)(pc1 + 0x70) = pu2[0x1c];
      *(unsigned int *)(pc1 + 0x74) = pu2[0x1d];
      *(unsigned int *)(pc1 + 0x78) = pu2[0x1e];
      *(unsigned int *)(pc1 + 0x7c) = pu2[0x1f];
      *(unsigned int *)(pc1 + 0x80) = pu2[0x20];
      *(unsigned int *)(pc1 + 0x84) = pu2[0x21];
      *(unsigned int *)(pc1 + 0x88) = pu2[0x22];
      *(unsigned int *)(pc1 + 0x8c) = pu2[0x23];
      pc1[0x59] = *(char *)((int)pu2 + 0x59);
      pc1[0x90] = pc1[0x90] + '\x01';
      *(unsigned int *)(pc1 + 0x94) = pu2[0x25];
      *(unsigned int *)(pc1 + 0x98) = pu2[0x26];
      *(unsigned int *)(pc1 + 0x9c) = pu2[0x27];
      *(unsigned int *)(pc1 + 0xa0) = pu2[0x28];
      *(unsigned int *)(pc1 + 0xa4) = pu2[0x29];
      *(unsigned int *)(pc1 + 0xa8) = pu2[0x2a];
      *(unsigned int *)(pc1 + 0xac) = pu2[0x2b];
      *(unsigned int *)(pc1 + 0xb0) = pu2[0x2c];
      *(unsigned int *)(pc1 + 0xb4) = pu2[0x2d];
      *(unsigned int *)(pc1 + 0xb8) = pu2[0x2e];
      *(unsigned int *)(pc1 + 0xbc) = pu2[0x2f];
      *(unsigned int *)(pc1 + 0xc0) = pu2[0x30];
      *(unsigned int *)(pc1 + 0xc4) = pu2[0x31];
      pc1[0x91] = *(char *)((int)pu2 + 0x91);
      pu2 = pu2 + 0x38;
      arg3 = arg3 + 0xe0;
      pc1 = pc1 + 0xe0;
      i4 = i4 + -1;
    } while (i4 != 0);
  }
  if (0 < i3) {
    pc1 = arg3 + 0x18;
    pu2 = (unsigned int *)(arg1 + 0x18);
    do {
      *arg3 = *arg3 + '\x01';
      *(unsigned int *)(pc1 + -0x14) = pu2[-5];
      *(unsigned int *)(pc1 + -0x10) = pu2[-4];
      *(unsigned int *)(pc1 + -0xc) = pu2[-3];
      *(unsigned int *)(pc1 + -8) = pu2[-2];
      *(unsigned int *)(pc1 + -4) = pu2[-1];
      *(unsigned int *)pc1 = *pu2;
      *(unsigned int *)(pc1 + 4) = pu2[1];
      *(unsigned int *)(pc1 + 8) = pu2[2];
      *(unsigned int *)(pc1 + 0xc) = pu2[3];
      *(unsigned int *)(pc1 + 0x10) = pu2[4];
      *(unsigned int *)(pc1 + 0x14) = pu2[5];
      *(unsigned int *)(pc1 + 0x18) = pu2[6];
      *(unsigned int *)(pc1 + 0x1c) = pu2[7];
      pc1[-0x17] = *(char *)((int)pu2 + -0x17);
      pu2 = pu2 + 0xe;
      arg3 = arg3 + 0x38;
      pc1 = pc1 + 0x38;
      i3 = i3 + -1;
    } while (i3 != 0);
  }
  return arg3;
}





















