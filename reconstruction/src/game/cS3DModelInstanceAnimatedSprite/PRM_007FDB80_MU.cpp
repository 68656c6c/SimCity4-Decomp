struct Seq79_007FDB80 { char unknown_0x00[0xc]; unsigned short w0c; bool Check(); };
struct Cnt79_007FDB80 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual unsigned short* S3(); };
struct Anim79_007FDB80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void SetFrame_007FDB80(int);
    char pad_0x4[0x30 - 4];
    Cnt79_007FDB80* m30;
    char pad_0x34[0x9c - 0x34];
    unsigned short mFrame;
    char pad_0x9e[0xa4 - 0x9e];
    Seq79_007FDB80* mSeq;
    char pad_0xa8[0xc0 - 0xa8];
    int mC0;
    char mMode;
    signed char mDir;
    int BuildFrame_007FDB80(unsigned int);
    int Tick();
};

#pragma code_seg(".text$007FDB80")
int Anim79_007FDB80::Tick()
{
    int next;
    if (mSeq)
    {
        if (mSeq->Check())
        {
            BuildFrame_007FDB80(mSeq->w0c);
        }
        return 2;
    }
    unsigned short n = *m30->S3();
    if (n > 1)
    {
        if (mDir > 0)
        {
            next = mFrame + 1;
            if (next < n)
            {
                SetFrame_007FDB80(next);
                return 2;
            }
            if (mMode == 3)
            {
                SetFrame_007FDB80(0);
                return 2;
            }
            if (mMode == 2)
            {
                SetFrame_007FDB80(mFrame - 1);
                mDir = -1;
                return 2;
            }
            mDir = 0;
            mC0 = 0;
        }
        else
        {
            if (mDir >= 0)
            {
                return 2;
            }
            if (mFrame > 0)
            {
                SetFrame_007FDB80(mFrame - 1);
                return 2;
            }
            if (mMode == 3)
            {
                SetFrame_007FDB80(n - 1);
                return 2;
            }
            if (mMode == 2)
            {
                SetFrame_007FDB80(mFrame + 1);
                mDir = 1;
                return 2;
            }
            mDir = 0;
            mC0 = 0;
        }
    }
    return 2;
}
#pragma code_seg()
