#include <math.h>
struct S_007FC1C0_007FC1C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void v13_007FC1C0();
    virtual void v14_007FC1C0(float);
    char unknown_0x04[0xb8];
    float speed; float pos; bool p4; signed char dir; bool loop;
    long F(float dt);
};
#pragma code_seg(".text$007FC1C0")
long S_007FC1C0_007FC1C0::F(float dt)
{
    if (speed == -100.0f)
    {
        v14_007FC1C0(-200.0f);
    }
    if (speed != 0.0f)
    {
        pos = (dt * speed) * dir + pos;
        float a = (float)fabs(pos);
        if (a >= 1.0f)
        {
            if (a >= 2.0f)
            {
                if (loop)
                {
                    do
                    {
                        v13_007FC1C0();
                        signed char c_149 = dir;
                        pos = pos - c_149;
                    }
                    while (fabs(pos) >= 1.0f);
                    return 2;
                }
                v13_007FC1C0();
                pos = 1.0f;
                return 2;
            }
            else
            {
                v13_007FC1C0();
                signed char c_23 = dir;
                pos = pos - c_23;
                return 2;
            }
        }
    }
    return 0;
}
#pragma code_seg()
