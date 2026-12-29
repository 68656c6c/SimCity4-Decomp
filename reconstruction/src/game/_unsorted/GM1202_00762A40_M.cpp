//@@block 00762A40
void __fastcall FUN_00762a40(int arg1, int _edx, float arg2);
int FUN_00762770(...);

#pragma code_seg(".text$00762A40")
void __fastcall FUN_00762a40(int arg1, int _edx, float arg2)
{
    float f1;
    float f2;
    if (*(float *)(arg1 + 0xf0) != arg2)
    {
        *(float *)(arg1 + 0xf0) = arg2;
        f2 = *(float *)(arg1 + 0xf4);
        f1 = *(float *)(arg1 + 0xf8);
        float r;
        if (f1 < arg2)
            r = arg2;
        else if (f1 > f2)
            r = f2;
        else
            r = f1;
        *(float *)(arg1 + 0xf8) = r;
        FUN_00762770();
    }
    return;
}
#pragma code_seg()




