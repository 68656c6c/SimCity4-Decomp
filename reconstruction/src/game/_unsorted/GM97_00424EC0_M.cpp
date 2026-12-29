struct G97E_Pt_00424EC0 { int x, y; };
#pragma code_seg(".text$00424EC0")
int G97E_00424EC0(const G97E_Pt_00424EC0 *a, const G97E_Pt_00424EC0 *b)
{
    if (a->x == b->x && a->y == b->y) return 1;
    return 0;
}
#pragma code_seg()
