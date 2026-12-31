struct G183_C_007FB1E0_007FB1E0 {
    virtual void v0_007FB1E0(); virtual void v1_007FB1E0(); virtual void v2_007FB1E0(); virtual void v3(); virtual void v4(); virtual void v5_007FB1E0(); virtual void v6_007FB1E0(); virtual void v7_007FB1E0(); virtual void v8_007FB1E0(); virtual void v9_007FB1E0(); virtual void v10_007FB1E0(); virtual void v11_007FB1E0();
    virtual int Count_007FB1E0();
    char pad_0x4[0x9c - 4];
    unsigned char flag;
    char unknown_0x9d[2];
    unsigned char frame;
    char unknown_0xa0[4];
    int d_a4;
    unsigned char mode;
    signed char dir;
    int NextFrame();
};
#pragma code_seg(".text$007FB1E0")
int G183_C_007FB1E0_007FB1E0::NextFrame()
{
    int n = Count_007FB1E0();
    if (n > 1)
    {
        if (dir > 0)
        {
            if (frame + 1 < n)
                frame++;
            else if (mode == 3)
                frame = 0;
            else if (mode == 2)
            {
                frame--;
                dir = -1;
            }
            else
            {
                dir = 0;
                d_a4 = 0;
            }
        }
        else if (dir < 0)
        {
            if (frame > 0)
                frame--;
            else if (mode == 3)
                frame = n - 1;
            else if (mode == 2)
            {
                frame++;
                dir = 1;
            }
            else
            {
                dir = 0;
                d_a4 = 0;
            }
        }
        flag = 1;
    }
    return 1;
}
#pragma code_seg()
