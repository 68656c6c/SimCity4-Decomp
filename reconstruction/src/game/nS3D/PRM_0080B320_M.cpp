typedef unsigned int uint; typedef unsigned short ushort;
int  FUN_0080ae80(unsigned int arg1, int arg2);
void __fastcall FUN_0080b320(int arg1, int _edx, int *arg2, int arg3);

#pragma code_seg(".text$0080B320")
void __fastcall FUN_0080b320(int arg1, int _edx, int *arg2, int arg3)
{
    unsigned int *pu1;
    unsigned int u2;
    pu1 = (unsigned int *)(*(int *)(arg2[2] + 4) + arg3 * 0xc);
    *(unsigned int *)(arg1 + 4) = *pu1;
    *(unsigned int *)(arg1 + 8) = pu1[2];
    *(unsigned int *)(arg1 + 0xc) = *(unsigned int *)*arg2;
    *(uint *)(arg1 + 0x10) = (uint)*(ushort *)(*arg2 + 4);
    *(unsigned int *)(arg1 + 0x14) = *(unsigned int *)(*arg2 + 8);
    *(unsigned int *)(arg1 + 0x18) = 3;
    if ((int *)arg2[1] != (int *)0x0)
    {
        *(int *)(arg1 + 0x1c) = *(int *)arg2[1] + pu1[1] * 2;
    }
    else
    {
        *(unsigned int *)(arg1 + 0x1c) = 0;
        *(int *)(arg1 + 0x14) = *(int *)(arg1 + 0x14) + pu1[1] * *(int *)(arg1 + 0x10);
    }
    u2 = FUN_0080ae80(*(unsigned int *)(arg1 + 4),*(unsigned int *)(arg1 + 8));
    *(unsigned int *)(arg1 + 0x20) = u2;
    *(unsigned int *)(arg1 + 0x28) = 0;
    return;
}
#pragma code_seg()
