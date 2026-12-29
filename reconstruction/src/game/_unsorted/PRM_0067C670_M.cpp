typedef unsigned int undefined4;
int __fastcall FUN_0067c670(int arg1, int _edx, int arg2);
int FUN_005fe940(...);

#pragma code_seg(".text$0067C670")
int __fastcall FUN_0067c670(int arg1, int _edx, int arg2)
{
    int *pi1;
    int *pi2;
    int loc_8 [2];
    pi1 = *(int **)(arg1 + 0x1c);
    loc_8[1] = 0;
    loc_8[0] = arg2;
    pi2 = (int *)FUN_005fe940(*(undefined4 *)(arg1 + 0x18),pi1,loc_8,(*(int * volatile*)&arg2),0);
    if ((pi2 != pi1) && (*pi2 == arg2))
    {
        return pi2[1];
    }
    return 0;
}
#pragma code_seg()
