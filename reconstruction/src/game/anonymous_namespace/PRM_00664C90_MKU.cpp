struct Rect854_00664C90 { int l, t, r, b; };
struct G854_00664C90 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual bool Begin(int);
  virtual void End(int);
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void FillRect(unsigned col, Rect854_00664C90* r);
  virtual void vfn_0x4c();
  virtual void Clip(unsigned col, Rect854_00664C90* r, int);
  virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
  virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
  virtual void vfn_0x74();
  virtual unsigned MakeColor(unsigned r, unsigned g, unsigned b);
};
__forceinline const int& min854_00664C90(const int& a, const int& b) { return b < a ? b : a; }
#pragma code_seg(".text$00664C90")
void FillWithTransparencyGrid854_00664C90(G854_00664C90* g, Rect854_00664C90* rc, unsigned c)
{
    unsigned b = (unsigned char)c;
    unsigned gg = (unsigned char)(c >> 8);
    unsigned a = c >> 24;
    unsigned r = (unsigned char)(c >> 16);
    unsigned light = g->MakeColor(((r - 0xe0) * a + 0xdf20) / 0xff, ((gg - 0xe0) * a + 0xdf20) / 0xff, ((b - 0xe0) * a + 0xdf20) / 0xff);
    unsigned dark = g->MakeColor(((r - 0xc0) * a + 0xbf40) / 0xff, ((gg - 0xc0) * a + 0xbf40) / 0xff, ((b - 0xc0) * a + 0xbf40) / 0xff);
    if (g->Begin(0x8001))
    {
        g->Clip(light, rc, 0);
        for (int y = rc->t; y < rc->b; y += 4)
        {
            for (int x = rc->l; x < rc->r; x += 4)
            {
                if ((x ^ y) & 4)
                {
                    int y4 = 4 + y;
                    int x4 = x + 4;
                    const int& bb = min854_00664C90(y4, rc->b);
                    const int& rr = min854_00664C90(x4, rc->r);
                    Rect854_00664C90 cell;
                    cell.l = x;
                    cell.t = y;
                    cell.r = rr;
                    cell.b = bb;
                    g->FillRect(dark, &cell);
                }
            }
        }
        g->End(0x8001);
    }
}
#pragma code_seg()
