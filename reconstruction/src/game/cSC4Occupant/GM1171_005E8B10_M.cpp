//@@block 005E8B10
#define D4(p) virtual void p##a(); virtual void p##b(); virtual void p##c(); virtual void p##d();
struct cSC4Occupant_005E8B10 {
  D4(a) D4(b) D4(c) virtual void d1(); virtual void d2(); virtual void d3();
  virtual void V15(unsigned a, int b);
  char pad_0xad[0x2b];
  unsigned char flags;
  void SetVisibility(char vis, char notify);
};
#pragma code_seg(".text$005E8B10")
void cSC4Occupant_005E8B10::SetVisibility(char vis, char notify)
{
    if (vis)
    {
        if (!(flags & 4))
        {
            flags |= 4;
            if (notify)
            {
                V15(0x99ef1145, 0);
            }
        }
    }
    else
    {
        if (flags & 4)
        {
            flags &= 0xfb;
            if (notify)
            {
                V15(0x99ef1145, 0);
            }
        }
    }
}
#pragma code_seg()





