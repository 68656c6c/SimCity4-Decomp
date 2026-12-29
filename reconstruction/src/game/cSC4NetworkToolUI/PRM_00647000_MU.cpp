//@@block 00647000
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct I8Win_00647000 {
    V1 V1 virtual void Release(); V1 virtual int Get4();
    V16 V4 V4 V4 V1 virtual I8Win_00647000 *Child(int);
    V1 virtual char Query(int, int, void **);
    V16 V1 V1 V1 virtual void Set56(int, int);
    V16 V16 V1 V1 V1 virtual void Redo();
};
struct I8Ref_00647000 { I8Win_00647000 *p; void **FUN_004f20a0(); };
struct I8Host_00647000 { V1 V1 V1 virtual I8Win_00647000 *Win(); };
struct I8Msg_00647000 { int type; unsigned int id; int p2; };
struct I8Base_00647000 { void FUN_006468b0(int); };
struct I8UI_00647000 {
    char pad_0xad0[0x23];
    char m23;
    char pad_0x24[0x64 - 0x24];
    float m64, m68, m6c;
    char pad_0x70[0x12c - 0x70];
    I8Host_00647000 *host;
    char DoWinProcMessage(int, I8Msg_00647000 *);
};
#pragma code_seg(".text$00647000")
char I8UI_00647000::DoWinProcMessage(int a1, I8Msg_00647000 *m)
{
    if (m->type != 3)
    {
        return 0;
    }
    {
        switch (m->id)
        {
            default:
            return 0;
            case 0x887113a3:
            switch (m->p2)
            {
                case 0x3001:
                {
                    I8Ref_00647000 w;
                    w.p = 0;
                    I8Win_00647000 *win = host->Win();
                    if (win->Query(0x3001, 0x21325207, w.FUN_004f20a0()))
                    {
                        I8Win_00647000 *a = host->Win()->Child(0x1000);
                        if (a)
                        {
                            I8Win_00647000 *b = a->Child(0x1001);
                            if (b)
                            {
                                b->Set56(0, -w.p->Get4());
                                a->Redo();
                            }
                        }
                    }
                    if (w.p)
                    {
                        w.p->Release();
                    }
                    break;
                }
                case 0x3000:
                {
                    I8Ref_00647000 w;
                    w.p = 0;
                    I8Win_00647000 *win = host->Win();
                    if (win->Query(0x3000, 0x21325207, w.FUN_004f20a0()))
                    {
                        int v = w.p->Get4();
                        m23 = 1;
                        float DoWinProcMessage = (float)v * 0.1f;
                        m68 = DoWinProcMessage;
                        m6c = DoWinProcMessage + m64;
                    }
                    if (w.p)
                    {
                        w.p->Release();
                    }
                    break;
                }
            }
            return 1;
            case 0x287259f6:
            int a_1 = m->p2;
            ((I8Base_00647000 *)((char *)this - 4))->FUN_006468b0(a_1);
            return 1;
        }
    }
    return 0;
}
#pragma code_seg()
