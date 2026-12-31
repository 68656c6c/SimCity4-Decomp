typedef unsigned int uint;
typedef int code(...);
int __fastcall FUN_005c3e50(int *arg1);
int * __fastcall FUN_005c61d0(int *arg1);
void *RZSTLAlloc(unsigned size);

#pragma code_seg(".text$005C3E50")
int __fastcall FUN_005c3e50(int *arg1)
{
  int i1;
  
  if (1 < (uint)arg1[1]) {
    i1 = arg1[1] - 1;
    arg1[1] = i1;
    return i1;
  }
  (**(code **)(*arg1 + 0x14))();
  return 0;
}

#pragma code_seg(".text$005C61D0")
int * __fastcall FUN_005c61d0(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x24);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  arg1[3] = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x24);
  arg1[3] = (int)pu1;
  arg1[4] = 0;
  *pu1 = 0;
  *(unsigned int *)(arg1[3] + 4) = 0;
  *(int *)(arg1[3] + 8) = arg1[3];
  *(int *)(arg1[3] + 0xc) = arg1[3];
  return arg1;
}
#pragma code_seg()
