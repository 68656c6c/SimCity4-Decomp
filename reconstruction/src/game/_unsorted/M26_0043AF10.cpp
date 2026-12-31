void __fastcall FUN_0043af10(unsigned int *arg1);

#pragma code_seg(".text$0043AF10")
void __fastcall FUN_0043af10(unsigned int *arg1)
{
  if ((unsigned char *)*arg1 != (unsigned char *)arg1[1]) {
    *(unsigned char *)*arg1 = 0;
    arg1[1] = *arg1;
  }
  return;
}
#pragma code_seg()
