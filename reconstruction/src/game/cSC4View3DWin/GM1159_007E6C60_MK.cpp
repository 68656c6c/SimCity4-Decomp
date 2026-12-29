//@@block 007E6C60
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define GV(T,a) (*(T*)(a))
#define FLD(T,p,o) (*(T*)((char*)(p)+(o)))
extern "C" double __cdecl pow(double, double);
#pragma intrinsic(pow)
struct View845c {
    V16 V16 V1 virtual void SetVel(int, float, float); virtual void Stop();
    void RecalcScrollVelocity();
};
#pragma code_seg(".text$007E6C60")
void View845c::RecalcScrollVelocity()
{
    int x = FLD(int, this, 0x350);
    int y = FLD(int, this, 0x354);
    int ax = FLD(int, this, 0x348);
    bool fast = ax != 0 || FLD(int, this, 0x34c) != 0;
    float sc = pow((double)1.2f, (double)(int)(float)FLD(int, FLD(char *, this, 0xf0), 0x108));
    float tbl[9] = { 3.9269909858703613f, 4.71238898f, 5.4977874755859375f, 3.14159265f, 0.0f, 0.0f, 2.35619449f, 1.57079633f, 0.785398163f };
    if (GV(char *, 0xb43cd8)[0xf09]) {
        FLD(int, this, 0x350) = 0;
        FLD(int, this, 0x354) = 0;
    }
    if (ax)
        x = ax;
    if (FLD(int, this, 0x34c))
        y = FLD(int, this, 0x34c);
    if (x == 0 && y == 0) {
        if (!FLD(char, this, 0x339))
            Stop();
    } else {
        float s = fast ? FLD(float, this, 0x344) : FLD(float, this, 0x340);
        SetVel(1, tbl[4 + x + y * 3], s * sc);
    }
}
#pragma code_seg()






