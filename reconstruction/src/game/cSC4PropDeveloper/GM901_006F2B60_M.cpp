extern unsigned char PTR_FUN_00ab29f8, PTR_FUN_00ab29e8, PTR_FUN_00ab29d0;
void RZSTLFree(void *block);
void __fastcall FUN_005650a0(void*);
void __fastcall FUN_006f2970(void*);
#pragma code_seg(".text$006F2B60")
void __fastcall FUN_006f2b60(unsigned* arg1)
{
  *arg1 = (unsigned)&PTR_FUN_00ab29f8;
  arg1[1] = (unsigned)&PTR_FUN_00ab29e8;
  arg1[2] = (unsigned)&PTR_FUN_00ab29d0;
  FUN_005650a0(arg1 + 0x29b);
  FUN_005650a0(arg1 + 0x299);
  FUN_005650a0(arg1 + 0x298);
  FUN_005650a0(arg1 + 0x297);
  unsigned *q = arg1 + 0x292;
  FUN_006f2970(q);
  unsigned v = q[1];
  if (v != 0) RZSTLFree((void*)v);
  if (arg1[0x288] != 0) RZSTLFree((void*)arg1[0x288]);
  if (arg1[0x281] != 0) RZSTLFree((void*)arg1[0x281]);
}
#pragma code_seg()




