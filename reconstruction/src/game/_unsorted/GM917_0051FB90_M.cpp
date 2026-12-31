extern unsigned int PTR_FUN_00a80810;
struct S4089b0 { void m4089b0(int, int, int, int *); };
#pragma code_seg(".text$0051FB90")
unsigned int * __fastcall FUN_0051fb90(unsigned int *arg1, int _edx, int arg2)
{
    int p = arg2;
    ((S4089b0 *)(arg1 + 1))->m4089b0(arg2 ? arg2 + 4 : 0, 0, -1, &arg2);
    arg1[0] = (unsigned int)&PTR_FUN_00a80810;
    arg1[4] = 0;
    int t1 = p + 0x14;
    ((S4089b0 *)(arg1 + 6))->m4089b0(t1 ? t1 + 4 : 0, 0, -1, &arg2);
    arg1[5] = (unsigned int)&PTR_FUN_00a80810;
    arg1[9] = 0;
    int t2 = p + 0x28;
    ((S4089b0 *)(arg1 + 11))->m4089b0(t2 ? t2 + 4 : 0, 0, -1, &arg2);
    arg1[10] = (unsigned int)&PTR_FUN_00a80810;
    arg1[0xe] = 0;
    arg1[0xf] = *(unsigned int *)(p + 0x3c);
    return arg1;
}
#pragma code_seg()




