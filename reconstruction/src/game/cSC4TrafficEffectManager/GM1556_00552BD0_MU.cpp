#include <list>
#define D1_00552BD0(n) virtual void n();
#define D4_00552BD0(n) D1_00552BD0(n##a) D1_00552BD0(n##b) D1_00552BD0(n##c) D1_00552BD0(n##d)
#define D16_00552BD0(n) D4_00552BD0(n##0) D4_00552BD0(n##1) D4_00552BD0(n##2) D4_00552BD0(n##3)


struct Obj_00552BD0_00552BD0
{
    virtual void v0_00552BD0(); virtual void v1_00552BD0(); virtual void Release(); virtual void v3();
    virtual void v4(); virtual void v5_00552BD0(); virtual void v6_00552BD0(); virtual void v7_00552BD0();
    virtual void GetPosition(float *pos); // +0x20
};
struct AR_00552BD0_00552BD0
{
    Obj_00552BD0_00552BD0 *p;
    ~AR_00552BD0_00552BD0() { if (p) p->Release(); }
    void Reset() { if (p) { Obj_00552BD0_00552BD0 *t = p; p = 0; t->Release(); } }
};
struct Eff_00552BD0_00552BD0
{
    int cx;
    int cz;
    char unknown_0x08[0x24];
    AR_00552BD0_00552BD0 obj;
    bool active;
    unsigned remaining;
};
struct Sub_00552BD0_00552BD0
{
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void a3(); virtual void a4();
    virtual void Remove(Obj_00552BD0_00552BD0 *o); // +0x38
};
struct Map_00552BD0_00552BD0
{
    D16_00552BD0(a) D16_00552BD0(b) D4_00552BD0(c0) D4_00552BD0(c1) D4_00552BD0(c2) D1_00552BD0(c3) D1_00552BD0(c4) D1_00552BD0(c5) virtual Sub_00552BD0_00552BD0 *Sub(); // +0xbc
    D16_00552BD0(d) D16_00552BD0(e) D4_00552BD0(f0) D4_00552BD0(f1) D4_00552BD0(f2) D1_00552BD0(f3) D1_00552BD0(f4) D1_00552BD0(f5)
    virtual bool ToCell(float x, float z, int *cx, int *cz); // +0x17c
};
extern Map_00552BD0_00552BD0 *Map_00b43cec_00552BD0;
struct Timer_00552BD0_00552BD0 { unsigned GetElapsedTime(); };
struct Mgr_00552BD0_00552BD0
{
    std::list<Eff_00552BD0_00552BD0> effects;
    int pad4;
    Timer_00552BD0_00552BD0 timer;
    char unknown_0x09[0x14];
    unsigned nextTime;
    unsigned lastTime;
    void UpdateAreas_00552BD0(Eff_00552BD0_00552BD0 *e);
    void Update();
};
#pragma code_seg(".text$00552BD0")
void Mgr_00552BD0_00552BD0::Update()
{
    unsigned now = timer.GetElapsedTime();
    if (now >= nextTime)
    {
        nextTime = now + 500;
        unsigned delta = now - lastTime;
        std::list<Eff_00552BD0_00552BD0>::iterator it = effects.begin();
        while (it != effects.end())
        {
            std::list<Eff_00552BD0_00552BD0>::iterator cur = it++;
            Eff_00552BD0_00552BD0 &e = *cur;
            if (e.remaining < delta)
            {
                if (e.active && e.obj.p)
                {
                    Map_00b43cec_00552BD0->Sub()->Remove(e.obj.p);
                    e.active = false;
                }
                e.obj.Reset();
                e.remaining = 0;
                effects.erase(cur);
            }
            else
            {
                e.remaining -= delta;
                if (e.obj.p)
                {
                    float pos[3];
                    e.obj.p->GetPosition(pos);
                    int cx, cz;
                    Map_00b43cec_00552BD0->ToCell(pos[0], pos[2], &cx, &cz);
                    if (e.cx != cx || e.cz != cz)
                    {
                        e.cz = cz;
                        e.cx = cx;
                        UpdateAreas_00552BD0(&e);
                    }
                }
            }
        }
        lastTime = now;
    }
}
#pragma code_seg()







