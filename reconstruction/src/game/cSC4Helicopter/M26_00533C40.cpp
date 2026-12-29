typedef unsigned int undefined4;
void __fastcall FUN_00533c40(int arg1);
int FUN_005e5620(...);

#pragma code_seg(".text$00533C40")
void __fastcall FUN_00533c40(int arg1)
{
  if (*(int *)(arg1 + 0x254) != 0) {
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0x94));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0x90));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xa8));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xac));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xb0));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0x98));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0x9c));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xb4));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xa0));
    FUN_005e5620(*(undefined4 *)(*(int *)(arg1 + 0x254) + 0xa4));
    FUN_005e5620(**(undefined4 **)(arg1 + 0x254));
    FUN_005e5620(*(undefined4 *)(arg1 + 0x254));
    *(undefined4 *)(arg1 + 0x254) = 0;
  }
  if (*(int *)(arg1 + 600) != 0) {
    FUN_005e5620(*(int *)(arg1 + 600));
    *(undefined4 *)(arg1 + 600) = 0;
  }
  return;
}
#pragma code_seg()
