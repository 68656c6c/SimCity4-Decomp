void __fastcall HandleStatusChanged(int arg1, int _edx, int arg2);


struct I524A {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void y0(); virtual void y1(); virtual void y2(); virtual void y3();
    virtual void z0(); virtual void z1(); virtual void z2(); virtual void z3();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void q0(); virtual void q1(); virtual void q2(); virtual bool s31(int); };
extern const float DAT_00a97c30;
struct I524B {
    virtual void y0(); virtual void y1(); virtual void y2(); virtual void y3();
    virtual void z0(); virtual void z1(); virtual void z2(); virtual void z3();
    virtual void q0(); virtual void q1(); virtual void q2(); virtual float s11(); };
#pragma code_seg(".text$00524C40")
void __fastcall HandleStatusChanged(int arg1, int _edx, int arg2)
{

    bool c1;
    float f2;
    if (((arg2 != *(int *)(arg1 + 0xa48)) &&
      (*(int *)(arg1 + 0xa48) = arg2, *(int *)(arg1 + 0x9f4) != 0)) &&
     ((arg2 == 1 || (arg2 == 2))))
    {
        if (*(int **)(arg1 + 0xa4c) != (int *)0x0)
        {
            c1 = (*(I524A **)(arg1 + 0xa4c))->s31(0x8000000);
            if (c1)
            {
                f2 = (*(I524B **)(arg1 + 0x9f4))->s11();
                if (!(f2 > DAT_00a97c30))
                {
                    f2 = DAT_00a97c30;
                }
                *(float *)(arg1 + 0xa88) = (float)f2;
                return;
            }
        }
        *(unsigned int *)(arg1 + 0xa88) = 0x3f800000;
    }
    return;
}
#pragma code_seg()




