double __fastcall GetSeaLevel(int arg1);

#pragma code_seg(".text$007AA500")
double __fastcall GetSeaLevel(int arg1)
{
  return (double)*(float *)(arg1 + 0x10);
}
#pragma code_seg()
