struct Clk13 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual unsigned Hour(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual unsigned Minute(); };
extern Clk13* g_clk13;
struct cSC4PropOccupant_005ED400 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void SetFlag(int, bool); char unknown_0x04[0x5a]; char m5e, m5f; void SetTimeOfDayRange(float a, float b); };
#pragma code_seg(".text$005ED400")
void cSC4PropOccupant_005ED400::SetTimeOfDayRange(float a, float b)
{
    m5e = (char)(a * 10.0f);
    m5f = (char)(b * 10.0f);
    if (a != b && a >= 0.0f && b >= 0.0f) {
        Clk13* c = g_clk13;
        bool on = false;
        float m = (float)c->Minute() * 0.016666668f;
        float t = (float)c->Hour() + m;
        if (t >= a && t <= b)
            on = true;
        SetFlag(1, on);
    }
}
#pragma code_seg()




