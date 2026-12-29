//@@block 00670630
typedef unsigned int uint;
typedef unsigned int undefined4;
int * __fastcall FUN_00670630(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
int FUN_0040d5e0(...);

struct RB670 { int create_node(uint *v); };
#pragma code_seg(".text$00670630")
int * __fastcall FUN_00670630(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6)
{
    int i1;
    int i2;
    if ((arg4 == *arg1) ||
     ((arg6 == 0 && ((arg3 != 0 || (*arg5 < *(uint *)(arg4 + 0x10)))))))
    {
        i2 = ((RB670*)arg1)->create_node(arg5);
        *(int *)(arg4 + 8) = i2;
        i1 = *arg1;
        if (arg4 == i1)
        {
            *(int *)(i1 + 4) = i2;
            *(int *)(*arg1 + 0xc) = i2;
        }
        else
        {
            if (arg4 == *(int *)(i1 + 8))
            {
                *(int *)(i1 + 8) = i2;
            }
        }
    }
    else
    {
        i2 = ((RB670*)arg1)->create_node(arg5);
        *(int *)(arg4 + 0xc) = i2;
        if (arg4 == *(int *)(*arg1 + 0xc))
        {
            *(int *)(*arg1 + 0xc) = i2;
        }
    }
    *(int *)(i2 + 4) = arg4;
    *(undefined4 *)(i2 + 8) = 0;
    *(undefined4 *)(i2 + 0xc) = 0;
    int a_11;
    a_11 = *arg1 + 4;
    FUN_0040d5e0(i2,a_11);
    arg1[1] = arg1[1] + 1;
    *arg2 = i2;
    return arg2;
}
#pragma code_seg()




