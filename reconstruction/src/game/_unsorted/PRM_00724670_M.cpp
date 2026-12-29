typedef unsigned int undefined4;
void __fastcall FUN_00724670(int *arg1, int _edx, int arg2);

#pragma code_seg(".text$00724670")
void __fastcall FUN_00724670(int *arg1, int _edx, int arg2)
{
    int i1;
    int i2;
    int i3;
    i1 = *arg1;
    if (i1 == 0)
    {
        *arg1 = arg2;
        *(undefined4 *)(arg2 + 0x14) = 0;
        return;
    }
    if (*(float *)(arg2 + 0xc) < *(float *)(i1 + 0xc))
    {
        *(int *)(arg2 + 0x14) = i1;
        *arg1 = arg2;
        return;
    }
    else
    {
        i2 = *(int *)(i1 + 0x14);
        while (true)
        {
            if (i2 == 0)
            {
                *(int *)(i1 + 0x14) = arg2;
                *(undefined4 *)(arg2 + 0x14) = 0;
                return;
            }
            i3 = *(int *)(i1 + 0x14);
            if (*(float *)(arg2 + 0xc) < *(float *)(i3 + 0xc))
            {
                break;
            }
            i2 = *(int *)(i3 + 0x14);
            i1 = i3;
        }
        *(int *)(arg2 + 0x14) = i3;
        *(int *)(i1 + 0x14) = arg2;
        return;
    }
}
#pragma code_seg()
