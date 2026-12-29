struct G109E_00623F40 { int p0; int p1; int flags; };
struct G109M_00623F40 { G109E_00623F40 *Find(unsigned k); };
void G109D_00623F40(int a, signed char *x, signed char *y);
struct cSC4NetworkTileNeighborhood {
    char p0[0x14]; int bx; int by; G109M_00623F40 *m; int p1; unsigned mask;
    int IsValidSolutionPos(int a);
};
#pragma code_seg(".text$00623F40")
int cSC4NetworkTileNeighborhood::IsValidSolutionPos(int a)
{
    signed char x, y;
    G109D_00623F40(a, &x, &y);
    int k = ((by + y) << 16) + bx + x;
    G109E_00623F40 *e = m->Find(k);
    if (e && (mask & e->flags)) return 0;
    return 1;
}
#pragma code_seg()
