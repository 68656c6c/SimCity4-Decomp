#include <math.h>
struct S_007FCFB0_007FCFB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void v13_007FCFB0();
    virtual void v14_007FCFB0(float);
    char unknown_0x04[0x9c];
    float speed; float pos; bool p4; signed char dir; char loop;
    long F(float dt);
};
#pragma code_seg(".text$007FCFB0")
long S_007FCFB0_007FCFB0::F(float dt)
{
    if (speed == -100.0f)
    {
        v14_007FCFB0(-200.0f);
    }
    if (speed != 0.0f)
    {
        float t = dt * speed;
        pos = t * dir + pos;
        float a = (float)fabs(pos);
        if (a >= 1.0f)
        {
            if (a >= 2.0f)
            {
                if (loop)
                {
                    do
                    {
                        v13_007FCFB0();
                        pos = pos - dir;
                    }
                    while (fabs(pos) >= 1.0f);
                    return 2;
                }
                v13_007FCFB0();
                pos = 1.0f;
                return 2;
            }
            else
            {
                v13_007FCFB0();
                pos = pos - dir;
                return 2;
            }
        }
    }
    return 0;
}
#pragma code_seg()
