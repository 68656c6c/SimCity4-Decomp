int __fastcall FUN_00706390(int arg1);
void *RZSTLAlloc(unsigned size);

















































#pragma code_seg(".text$00706390")
int __fastcall FUN_00706390(int arg1)
{
  unsigned char *pu1;
  
  *(unsigned int *)(arg1 + 0x4c) = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x14);
  *(unsigned char **)(arg1 + 0x4c) = pu1;
  *(unsigned int *)(arg1 + 0x50) = 0;
  *pu1 = 0;
  *(unsigned int *)(*(int *)(arg1 + 0x4c) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x4c) + 8) = *(int *)(arg1 + 0x4c);
  *(int *)(*(int *)(arg1 + 0x4c) + 0xc) = *(int *)(arg1 + 0x4c);
  *(unsigned int *)(arg1 + 0x58) = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x14);
  *(unsigned char **)(arg1 + 0x58) = pu1;
  *(unsigned int *)(arg1 + 0x5c) = 0;
  *pu1 = 0;
  *(unsigned int *)(*(int *)(arg1 + 0x58) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x58) + 8) = *(int *)(arg1 + 0x58);
  *(int *)(*(int *)(arg1 + 0x58) + 0xc) = *(int *)(arg1 + 0x58);
  {
  unsigned int *v = (unsigned int *)(arg1 + 100);
  v[0] = 0;
  v[1] = 0;
  v[2] = 0;
  }
  {
  *(unsigned int *)(arg1 + 0x8c) = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x18);
  *(unsigned char **)(arg1 + 0x8c) = pu1;
  *(unsigned int *)(arg1 + 0x90) = 0;
  *pu1 = 0;
  *(unsigned int *)(*(int *)(arg1 + 0x8c) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x8c) + 8) = *(int *)(arg1 + 0x8c);
  *(int *)(*(int *)(arg1 + 0x8c) + 0xc) = *(int *)(arg1 + 0x8c);
  }
  return arg1;
}

































