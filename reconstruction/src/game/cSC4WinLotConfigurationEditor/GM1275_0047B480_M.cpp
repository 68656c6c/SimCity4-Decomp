//@@block 0047B480
typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int undefined4;
void __fastcall FUN_0047b480(int arg1, int _edx, int arg2, char arg3);

#pragma code_seg(".text$0047B480")
void __fastcall FUN_0047b480(int arg1, int _edx, int arg2, char arg3)
{
    float f2;
    float f3;
    float r[4];
    int g = *(int *)(arg1 + 400);
    f3 = (float)(int)((uint)*(byte *)(g + 0x20) << 4);
    r[3] = (float)(int)((uint)*(byte *)(g + 0x21) << 4);
#define f1 r[3]
    if (arg3 != '\0')
    {
        if (*(float *)(arg2 + 0x18) < 0.05f)
        {
            f2 = 0.05f - *(float *)(arg2 + 0x18);
            *(float *)(arg2 + 4) = f2 + *(float *)(arg2 + 4);
            *(float *)(arg2 + 0x18) = f2 + *(float *)(arg2 + 0x18);
            *(float *)(arg2 + 0x10) = f2 + *(float *)(arg2 + 0x10);
        }
        if (*(float *)(arg2 + 0x1c) < 0.05f)
        {
            f2 = 0.05f - *(float *)(arg2 + 0x1c);
            *(float *)(arg2 + 0xc) = f2 + *(float *)(arg2 + 0xc);
            *(float *)(arg2 + 0x1c) = f2 + *(float *)(arg2 + 0x1c);
            *(float *)(arg2 + 0x14) = f2 + *(float *)(arg2 + 0x14);
        }
        f3 = f3 - 0.05f;
        if (f3 < *(float *)(arg2 + 0x10))
        {
            f3 = *(float *)(arg2 + 0x10) - f3;
            *(float *)(arg2 + 4) = *(float *)(arg2 + 4) - f3;
            *(float *)(arg2 + 0x18) = *(float *)(arg2 + 0x18) - f3;
            *(float *)(arg2 + 0x10) = *(float *)(arg2 + 0x10) - f3;
        }
        f1 = f1 - 0.05f;
        if (!(f1 < *(float *)(arg2 + 0x14)))
        {
            goto LAB_0047b61c;
        }
        f1 = *(float *)(arg2 + 0x14) - f1;
    }
    else
    {
        if (*(float *)(arg2 + 4) < 0.05f)
        {
            f2 = 0.05f - *(float *)(arg2 + 4);
            *(float *)(arg2 + 4) = f2 + *(float *)(arg2 + 4);
            *(float *)(arg2 + 0x18) = f2 + *(float *)(arg2 + 0x18);
            *(float *)(arg2 + 0x10) = f2 + *(float *)(arg2 + 0x10);
        }
        if (*(float *)(arg2 + 0xc) < 0.05f)
        {
            f2 = 0.05f - *(float *)(arg2 + 0xc);
            *(float *)(arg2 + 0xc) = f2 + *(float *)(arg2 + 0xc);
            *(float *)(arg2 + 0x1c) = f2 + *(float *)(arg2 + 0x1c);
            *(float *)(arg2 + 0x14) = f2 + *(float *)(arg2 + 0x14);
        }
        f3 = f3 - 0.05f;
        if (f3 < *(float *)(arg2 + 4))
        {
            f3 = *(float *)(arg2 + 4) - f3;
            *(float *)(arg2 + 4) = *(float *)(arg2 + 4) - f3;
            *(float *)(arg2 + 0x18) = *(float *)(arg2 + 0x18) - f3;
            *(float *)(arg2 + 0x10) = *(float *)(arg2 + 0x10) - f3;
        }
        f1 = f1 - 0.05f;
        if (!(f1 < *(float *)(arg2 + 0xc)))
        {
            goto LAB_0047b61c;
        }
        f1 = *(float *)(arg2 + 0xc) - f1;
    }
    *(float *)(arg2 + 0xc) = *(float *)(arg2 + 0xc) - f1;
    *(float *)(arg2 + 0x1c) = *(float *)(arg2 + 0x1c) - f1;
    *(float *)(arg2 + 0x14) = *(float *)(arg2 + 0x14) - f1;
    LAB_0047b61c:
    if (*(float *)(arg2 + 4) < 0.0f)
    {
        *(undefined4 *)(arg2 + 4) = 0;
    }
    return;
}
#pragma code_seg()










