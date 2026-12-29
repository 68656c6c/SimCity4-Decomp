// flags: vc6pp
typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_0086ac10();
int FUN_0086ac20(...);
undefined4  FUN_0086d1e0(int arg1, int arg2, int arg3, int arg4);
int FUN_00868890(...);
int FUN_008688a0(...);

#pragma code_seg(".text$0086AC10")
void  FUN_0086ac10()
{
  FUN_00868890();
  FUN_0086ac20();
  FUN_008688a0();
  return;
}

#pragma code_seg(".text$0086D1E0")
undefined4  FUN_0086d1e0(int arg1, int arg2, int arg3, int arg4)
{
  if (arg3 == 1) {
    if (arg4 == 1) {
      if (*(int *)(arg2 + 8) == 0) {
        *(int *)(arg1 + 0x10) = arg2;
        *(int *)(arg2 + 8) = arg1;
        *(undefined1 *)(arg2 + 0x1a) = 1;
        return 0;
      }
    }
    else if ((arg4 == 2) && (*(int *)(arg2 + 0xc) == 0)) {
      *(int *)(arg1 + 0x10) = arg2;
      *(int *)(arg2 + 0xc) = arg1;
      *(undefined1 *)(arg2 + 0x1a) = 1;
      return 0;
    }
  }
  else if (arg3 == 2) {
    if (arg4 == 1) {
      if (*(int *)(arg2 + 8) == 0) {
        *(int *)(arg1 + 0x14) = arg2;
        *(int *)(arg2 + 8) = arg1;
        *(undefined1 *)(arg2 + 0x1a) = 2;
        return 0;
      }
    }
    else if ((arg4 == 2) && (*(int *)(arg2 + 0xc) == 0)) {
      *(int *)(arg1 + 0x14) = arg2;
      *(int *)(arg2 + 0xc) = arg1;
      *(undefined1 *)(arg2 + 0x1a) = 2;
      return 0;
    }
  }
  return 0xffffffff;
}
#pragma code_seg()
