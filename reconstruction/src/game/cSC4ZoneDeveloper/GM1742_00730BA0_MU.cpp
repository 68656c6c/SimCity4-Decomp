struct Rect73_00730BA0 { int x0, y0, x1, y1; };
extern int DAT_00ab3680_00730BA0[];
struct Dev73_00730BA0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual char CanDevelop_00730BA0(int x, int y, unsigned char t);
  char FUN_0072fe80_00730BA0(int, int, int, int, int);
  void FUN_0072a2a0_00730BA0(int, int, int, int, int);
  void ExtendAsStreets(Rect73_00730BA0* r, int type);
};
#pragma code_seg(".text$00730BA0")
void Dev73_00730BA0::ExtendAsStreets(Rect73_00730BA0* r, int type)
{
    int t = DAT_00ab3680_00730BA0[type];
    for (int x = r->x0; x <= r->x1; ++x)
    {
        for (int y = r->y0; y <= r->y1; ++y)
        {
            if (!CanDevelop_00730BA0(x, y, t))
                continue;
            int count = 0;
            int dir = -1;
            for (int i = 0; i <= 3; ++i)
            {
                if (FUN_0072fe80_00730BA0(x, y, t, i, 0) || FUN_0072fe80_00730BA0(x, y, t, i, 10) || FUN_0072fe80_00730BA0(x, y, t, i, 3) ||
                    FUN_0072fe80_00730BA0(x, y, t, i, 0xb) || (((x + y) & 1) && FUN_0072fe80_00730BA0(x, y, t, i, 6)))
                {
                    if (++count > 1)
                        break;
                    dir = i;
                }
            }
            if (count == 1)
            {
                int tx = x, ty = y;
                switch (dir)
                {
                case 3: tx = r->x1; break;
                case 0: ty = r->y1; break;
                case 1: tx = r->x0; break;
                case 2: ty = r->y0; break;
                }
                if (x != tx || y != ty)
                    FUN_0072a2a0_00730BA0(x, y, tx, ty, 0);
            }
        }
    }
}
#pragma code_seg()
