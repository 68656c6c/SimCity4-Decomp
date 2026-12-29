typedef unsigned int uint;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef int code(...);
int __fastcall FUN_005c3e50(int *arg1);
int * __fastcall FUN_005c61d0(int *arg1);
int FUN_0090cf54(...);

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
  undefined1 *pu1;
  
  *arg1 = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x24);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(undefined4 *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  arg1[3] = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x24);
  arg1[3] = (int)pu1;
  arg1[4] = 0;
  *pu1 = 0;
  *(undefined4 *)(arg1[3] + 4) = 0;
  *(int *)(arg1[3] + 8) = arg1[3];
  *(int *)(arg1[3] + 0xc) = arg1[3];
  return arg1;
}
#pragma code_seg()
