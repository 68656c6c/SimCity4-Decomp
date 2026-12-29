//@@block 004B2F30
void __stdcall FUN_004b2f30_004B2F30(int arg1);
struct E2F30_1331_004B2F30 { void *p; int a, b, c; };
struct O2F30_1331_004B2F30 { int h[2]; E2F30_1331_004B2F30 e[4]; };
int FUN_0090cf63_004B2F30(...);

#pragma code_seg(".text$004B2F30")
void __stdcall FUN_004b2f30_004B2F30(int arg1)
{
    E2F30_1331_004B2F30 *e = ((O2F30_1331_004B2F30 *)arg1)->e + 4;
    int n = 4;
    do
    {
        --e;
        if (e->p != 0)
        {
            FUN_0090cf63_004B2F30(e->p);
        }
    }
    while (--n != 0);
    if (!(arg1 == 0))
    {
        FUN_0090cf63_004B2F30(arg1);
    }
}
#pragma code_seg()





