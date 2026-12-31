#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct G995p_Unk_004EF170 { virtual void v0_004EF170(); virtual void AddRef(); virtual void Release(); };
G995p_Unk_004EF170* __cdecl G995p_SS_004EF170();
struct G995p_Data_004EF170 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int GetA();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int GetB();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual unsigned GetTime(); };
struct G995p_Msg_004EF170 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned long GetType(); virtual void vfn_0x14(); virtual G995p_Data_004EF170* GetData(); };
struct G995p_Snd_004EF170 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Play(unsigned long, int, int, int, int); };
__forceinline const float& G995p_min_004EF170(const float& a, const float& b) { return b < a ? b : a; }
struct G995p_H_004EF170 {
    char pad_0x0[0x14];      // TODO(layout)
    G995p_Snd_004EF170* mSound;       // +0x14
    int mEnabled;            // +0x18
    void Start(unsigned long id, int ch, int loop, int vol, int x);
    void Stop_004EF170(int ch);
    bool HandleTorchControlMessages(G995p_Msg_004EF170* msg);
};
struct G995p_Ref_004EF170 {
    G995p_Unk_004EF170* p;
    G995p_Ref_004EF170(G995p_Unk_004EF170* x) : p(x) { if (p) p->AddRef(); }
    ~G995p_Ref_004EF170() { if (p) p->Release(); }
};
#pragma code_seg(".text$004EF170")
bool G995p_H_004EF170::HandleTorchControlMessages(G995p_Msg_004EF170* msg)
{
    static bool g995p_f0;
    static bool g995p_f1;
    static float g995p_avg;
    static int g995p_lastB;
    static int g995p_lastA;
    static unsigned g995p_lastTime;
    if (!mEnabled)
        return false;
    G995p_Ref_004EF170 service(G995p_SS_004EF170());
    if (!service.p)
        return false;
    if (!msg)
        return false;
    int a = msg->GetData()->GetA();
    int b = msg->GetData()->GetB();
    unsigned t = msg->GetData()->GetTime();
    float dt = (float)(t - g995p_lastTime);
    float p[2] = { (float)a, (float)b };
    float l[2] = { (float)g995p_lastA, (float)g995p_lastB };
    float d[2] = { p[0] - l[0], p[1] - l[1] };
    float speed;
    if (dt != 0.0f)
    {
        speed = (float)sqrt(d[1] * d[1] + d[0] * d[0]) / (dt * 0.01f);
    }
    else
    {
        speed = 0.0;
    }
    float lim = 60.0f;
    float avg = (g995p_avg + G995p_min_004EF170(speed, lim)) * 0.5f;
    float fs_1 = avg * 424.0f;
    int vol = (int)(fs_1 * 0.016666668f);
    switch (msg->GetType())
    {
        case 0x4a106126:
        if (g995p_f1)
        {
            long v = vol + 600;
            mSound->Play(0x4a451915, 0x602, v, 0, 0);
            mSound->Play(0x4a451915, 0x603, v, 0, 0);
        }
        break;
        case 0x0a106122:
        g995p_f1 = false;
        break;
        case 0x8a10611a:
        Stop_004EF170(0x601);
        Stop_004EF170(0x602);
        Stop_004EF170(0x603);
        break;
        case 0xaa96fe8f:
        {
            bool on = msg->GetData()->GetA() != 0;
            if (on && !g995p_f0)
            {
                g995p_f0 = true;
                Start(0x6a10abcf, 0x600, 0, 0x400, 0x200);
                Start(0x0a10ad41, 0x602, 1, vol + 600, 0x200);
                Start(0x2aa73c50, 0x603, 1, 0x400 - vol, 0x200);
                Stop_004EF170(0x601);
                break;
            }
            if (on || !g995p_f0)
                break;
            g995p_f0 = false;
            Stop_004EF170(0x602);
            Stop_004EF170(0x603);
        }
        case 0x2a106113:
        Start(0x6a10ac51, 0x601, 1, 0x400, 0x200);
        break;
        case 0x8a10611d:
        g995p_f1 = true;
        break;
    }
    g995p_lastA = a;
    g995p_lastB = b;
    g995p_lastTime = t;
    g995p_avg = avg;
    return false;
}
#pragma code_seg()
