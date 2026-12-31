typedef unsigned int uint;
void __fastcall FUN_006c7020(int arg1, int _edx, int arg2);
void *RZSTLAlloc(unsigned size);

struct G_6C7020 { void Reserve(uint, int); };
#pragma code_seg(".text$006C7020")
void __fastcall FUN_006c7020(int arg1, int _edx, int arg2)
{
    unsigned int u1;
    uint u2;
    uint u3;
    u3 = arg2 + 0x1fU >> 5;
    if (u3 + 1 > (uint)(*(int *)(arg1 + 0x24) - (*(int *)(arg1 + 0x1c) - *(int *)(arg1 + 0x20) >> 2)))
    {
        ((G_6C7020 *)arg1)->Reserve(u3,0);
    }
    for (u2 = 1; u2 <= u3; u2 = u2 + 1)
    {
        u1 = (int)RZSTLAlloc(0x80);
        *(unsigned int *)(*(int *)(arg1 + 0x1c) + u2 * 4) = u1;
    }
}
#pragma code_seg()





