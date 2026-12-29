typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __fastcall FUN_0043af10(undefined4 *arg1);

#pragma code_seg(".text$0043AF10")
void __fastcall FUN_0043af10(undefined4 *arg1)
{
  if ((undefined1 *)*arg1 != (undefined1 *)arg1[1]) {
    *(undefined1 *)*arg1 = 0;
    arg1[1] = *arg1;
  }
  return;
}
#pragma code_seg()
