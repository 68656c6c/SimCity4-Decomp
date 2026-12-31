struct G171_O_007C2B40_007C2B40 { virtual void v0_007C2B40(); virtual void v1_007C2B40(); virtual void v2_007C2B40(); virtual void v3(); virtual void v4();
  virtual void v5_007C2B40(); virtual void v6_007C2B40(); virtual void v7_007C2B40(); virtual void v8_007C2B40(); virtual void v9_007C2B40(); virtual void v10_007C2B40();
  virtual void v11_007C2B40(); virtual void v12_007C2B40();
  virtual int Flags();
  virtual void v14_007C2B40(); virtual unsigned char *Get3c(void *out); };
struct G171_F_007C2B40_007C2B40 { char unknown_0x00[6]; union { unsigned short w; struct { unsigned short x0:6, b6:1, x7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, x14:2; } s; }; };
struct G171_R_007C2B40_007C2B40 {
  void Upd(G171_O_007C2B40_007C2B40 *o, G171_F_007C2B40_007C2B40 *f);
};
#pragma code_seg(".text$007C2B40")
void G171_R_007C2B40_007C2B40::Upd(G171_O_007C2B40_007C2B40 *o, G171_F_007C2B40_007C2B40 *f)
{
    char tmp[20];
    int b = o->Flags();
    f->w &= 0xc01f;
    if (b & 1)
        f->w |= 0x20;
    if (*o->Get3c(tmp) & 4)
        f->w |= 0x101;
    else
    {
        if (!(*o->Get3c(tmp) & 2))
        {
            if (b & 2)
                f->s.b6 = 1;
            if (!(b & 4))
                goto L;
        }
        f->s.b8 = 1;
    }
L:
    if (b & 8)
        f->s.b9 = 1;
    if (b & 0xf0)
    {
        if (b & 0x10) f->s.b10 = 1;
        if (b & 0x20) f->s.b11 = 1;
        if (b & 0x40) f->s.b12 = 1;
        if (b & 0x80) f->s.b13 = 1;
    }
    else
        f->s.b11 = 1;
}
#pragma code_seg()
