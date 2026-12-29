//@@block 0055BA20
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" double fabs(double);
#pragma intrinsic(fabs)
struct cSC4Vehicle {
    V16 V4 V4 V4 V1 V1 V1 virtual bool s7c(int);
    V64 V16 V16 virtual void s200();
    V16 V16 V4 V4 V4 V1 V1 V1 virtual void s2c0(int, int);
    V4 V4 V4 V1 V1 virtual void s2fc(float);
    char pad_0xad[0x250]; float v254;
    bool TA_DoAnimationTick(int, float);
    bool DoAnimationTick(int n, float dt);
};
#pragma code_seg(".text$0055BA20")
bool cSC4Vehicle::DoAnimationTick(int n, float dt)
{
    if (s7c(0x80000)) s2fc(dt);
    bool r = TA_DoAnimationTick(n, dt);
    if (!((float)fabs(v254) < 0.0001f)) {
        if (v254 < 0.0f) {
            v254 = dt * 0.001f + v254;
            if (v254 >= 0.0f) {
                v254 = 0.0f;
                s2c0(0, 0);
            }
        } else {
            v254 = v254 - dt * 0.001f;
            if (v254 <= 0.0f) {
                v254 = 0.0f;
                s2c0(1, 0);
            }
        }
    }
    s200();
    return r;
}
#pragma code_seg()









