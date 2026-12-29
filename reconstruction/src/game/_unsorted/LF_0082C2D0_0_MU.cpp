//@@block 0082C2D0
struct G133O_0082C2D0_0082C2D0 { virtual void v0_0082C2D0(); virtual void v1_0082C2D0(); virtual void v2_0082C2D0(); virtual void v3(); virtual void v4(); virtual void v5_0082C2D0(); virtual void v6_0082C2D0(); virtual void v7_0082C2D0(); virtual void v8_0082C2D0(); virtual void v9_0082C2D0(); virtual void v10_0082C2D0();
    virtual void SetW(float w); };
inline const float &G133max_0082C2D0_0082C2D0(const float &a, const float &b) { return a < b ? b : a; }
struct G133C_0082C2D0_0082C2D0 {
    char pad_0xad[0x28]; G133O_0082C2D0_0082C2D0 *o; char pad_0x2c[0x4c - 0x2c]; float w; int iw;
    void SetLineThickness(float t);
};
#pragma code_seg(".text$0082C2D0")
void G133C_0082C2D0_0082C2D0::SetLineThickness(float t)
{
    if (w != t)
    {
        float z = 0.0f;
        t = G133max_0082C2D0_0082C2D0(z, t);
        const float c_27 = 0.5f;
        w = t;
        iw = (int)(c_27 + t);
        if (iw == 0)
        {
            iw = 1;
        }
        if (o)
        {
            o->SetW(t);
        }
    }
}
#pragma code_seg()


