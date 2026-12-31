struct E20 { int d[5]; };
struct Curve { E20* b; E20* e; float GetOutputValue(float); };
struct cSTEVolcanoLava { void SetLavaProductionRate(float); void SetSolidificationRate(float); };
struct Sub {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetState(int); };
extern bool g_b22bb9;
extern Curve* g_b22bb4;
extern Curve* g_b22bb0;
extern float g_b0a1fc;
extern float g_b0a1f8;
struct cSC4DisasterInstanceVolcano {
    void* vt; Sub m4; char unknown_0x08[0x1c]; int m24; char unknown_0x28[0x18]; bool m40; char m41; bool m42; char unknown_0x43[9];
    cSTEVolcanoLava* m4c; unsigned m50;
    void EndVolcanoLava();
    void DoAnimationTick(unsigned);
};
#pragma code_seg(".text$0057FB90")
void cSC4DisasterInstanceVolcano::DoAnimationTick(unsigned dt)
{
    if (g_b22bb9 && m40) {
        m50 += dt;
        float t = (float)m50 * 1e-6f;
        if (t > g_b0a1fc) {
            EndVolcanoLava();
            if (!m42) m4.SetState(3);
            else m4.SetState(8);
            return;
        }
        if (m24 == 5) {
            float a = 0.0f;
            float b = 0.0f;
            if (g_b22bb4->e - g_b22bb4->b) a = g_b22bb4->GetOutputValue(t / g_b0a1fc) * g_b0a1f8 * 1e-5f;
            if (g_b22bb4->e - g_b22bb4->b) b = g_b22bb0->GetOutputValue(t / g_b0a1fc) * 1e-5f;
            m4c->SetLavaProductionRate(a);
            m4c->SetSolidificationRate(b);
        }
    }
}
#pragma code_seg()





