void __fastcall FUN_00533c40(int arg1);

#pragma code_seg(".text$00533C40")
void __fastcall FUN_00533c40(int arg1)
{
  if (*(int *)(arg1 + 0x254) != 0) {
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0x94));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0x90));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xa8));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xac));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xb0));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0x98));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0x9c));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xb4));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xa0));
    operator delete((void *)*(unsigned int *)(*(int *)(arg1 + 0x254) + 0xa4));
    operator delete((void *)(**(unsigned int **)(arg1 + 0x254)));
    operator delete((void *)*(unsigned int *)(arg1 + 0x254));
    *(unsigned int *)(arg1 + 0x254) = 0;
  }
  if (*(int *)(arg1 + 600) != 0) {
    operator delete((void *)*(int *)(arg1 + 600));
    *(unsigned int *)(arg1 + 600) = 0;
  }
  return;
}
#pragma code_seg()
