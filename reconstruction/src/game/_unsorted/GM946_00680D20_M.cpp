extern unsigned long PTR_FUN_00a80810;
struct S4089b0 { unsigned char m4089b0(int, int, int, int *); };
#pragma code_seg(".text$00680D20")
unsigned long * __fastcall FUN_00680d20(unsigned long *arg1, int _edx, int arg2)
{
    int p;
    p = arg2;
    ((S4089b0 *)(arg1 + 1))->m4089b0(arg2 ? arg2 + 4 : 0, 0, -1, &arg2);
    arg1[0] = (unsigned long)&PTR_FUN_00a80810;
    arg1[4] = 0;
    int q = p + 0x14;
    ((S4089b0 *)(arg1 + 6))->m4089b0(q ? q + 4 : 0, 0, -1, &arg2);
    arg1[5] = (unsigned long)&PTR_FUN_00a80810;
    arg1[9] = 0;
    *(char *)(arg1 + 10) = *(char *)(p + 0x28);
    return arg1;
}
#pragma code_seg()




