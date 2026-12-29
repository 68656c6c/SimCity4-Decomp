//@@block 00802B00

















































struct Pool_00802B00_00802B00 { void Free_008020F0(void *p); };
extern Pool_00802B00_00802B00 DAT_00b0e368_00802B00;
struct Inst_00802B00_00802B00 {
    void Dtor_00802620_00802B00();
    Inst_00802B00_00802B00 *DelDtor(unsigned char f);
};
#pragma code_seg(".text$00802B00")
Inst_00802B00_00802B00 *Inst_00802B00_00802B00::DelDtor(unsigned char f)
{
  Dtor_00802620_00802B00();
  if ((f & 1) && this) {
    DAT_00b0e368_00802B00.Free_008020F0(this);
  }
  return this;
}











































































