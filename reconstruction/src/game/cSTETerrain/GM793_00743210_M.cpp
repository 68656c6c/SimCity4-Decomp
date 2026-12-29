//@@block 00743210
struct B1 { int b1; };
struct B2 { int b2; };
struct G : B1, B2 {
  char pad_u1[0x20]; int xmax; int zmax; int a30; int a34; int w; unsigned h;
  char q[0x6c - 0x40]; char* cells;
};
typedef char (G::*PMF)(int);
struct H { void Apply(int r, PMF t, PMF act, unsigned short mask); };
struct Rc { int x0, y0, x1, y1; };
#pragma code_seg(".text$00743210")
void H::Apply(int r, PMF t, PMF act, unsigned short mask)
{
  G* g = (G*)this;
  for (unsigned y = 0; y < g->h; y++) {
    int idx = g->w * y;
    for (unsigned x = 0; x < (unsigned)g->w; x++, idx++) {
      if ((g->*t)(idx)) {
        Rc rc;
        rc.y0 = y - r;
        rc.x0 = x - r;
        rc.x1 = x + r;
        rc.y1 = y + r;
        if (rc.y0 < 0) rc.y0 = 0;
        if (rc.x0 < 0) rc.x0 = 0;
        if (rc.x1 > g->xmax) rc.x1 = g->xmax;
        if (rc.y1 > g->zmax) rc.y1 = g->zmax;
        for (int cy = rc.y0; cy <= rc.y1; cy++) {
          int i = g->w * cy + rc.x0;
          if (rc.x0 <= rc.x1) {
            int o = i * 0x24;
            int n = rc.x1 - rc.x0 + 1;
            do {
              if ((g->*act)(i))
                *(unsigned short*)(g->cells + o + 0x22) |= mask;
              i++;
              o += 0x24;
            } while (--n);
          }
        }
      }
    }
  }
}
#pragma code_seg()



