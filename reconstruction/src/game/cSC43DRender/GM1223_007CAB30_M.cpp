//@@block 007CAB30
typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __fastcall FUN_007cab30(int arg1, int _edx, undefined4 arg2, int arg3, int arg4, int arg5);

struct R7CA_ { void PMCQ(); void RQG(undefined4, int, int, int); void CDRQ(); };
struct V7CA_ { void BDF(int, int); };
#pragma code_seg(".text$007CAB30")
void __fastcall FUN_007cab30(int arg1, int _edx, undefined4 arg2, int arg3, int arg4, int arg5)
{
    if (arg3 != arg5)
    {
        if (*(int *)(arg1 + 0x1c4) != *(int *)(arg1 + 0x1c8))
        {
            ((R7CA_ *)arg1)->PMCQ();
        }
        *(undefined1 *)(arg1 + 0x109) = 1;
        *(undefined1 *)(arg1 + 0x65) = 0;
        *(float *)(*(int *)(arg1 + 0x11c) + 0x10) = (float)arg4;
        *(int *)(*(int *)(arg1 + 0x11c) + 0x14) = arg4;
        *(int *)(*(int *)(arg1 + 0x11c) + 0x18) = arg5;
        ((R7CA_ *)arg1)->RQG(arg2,arg3,arg4,arg5);
        ((V7CA_ *)*(int *)(arg1 + 0x114))->BDF(arg1 + 0x70,arg1 + 0x78);
        *(undefined1 *)(arg1 + 0x160) = 0;
        *(undefined1 *)(arg1 + 0x174) = 0;
        *(int *)(arg1 + 0x15c) = *(int *)(arg1 + 0x15c) + 1;
        ((R7CA_ *)arg1)->CDRQ();
    }
    return;
}
#pragma code_seg()



