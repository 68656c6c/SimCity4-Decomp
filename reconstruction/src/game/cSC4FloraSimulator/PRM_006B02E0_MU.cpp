struct G207V_006B02E0 {
    virtual void v00_006B02E0(); virtual void v01_006B02E0(); virtual void v02_006B02E0(); virtual void v03_006B02E0();
    virtual void v04_006B02E0(); virtual void v05_006B02E0(); virtual void v06_006B02E0(); virtual void v07_006B02E0();
    virtual void v08_006B02E0(); virtual void v09_006B02E0(); virtual void v0a_006B02E0(); virtual void v0b_006B02E0();
    virtual void v0c_006B02E0(); virtual float Get34(float x, float y);
    virtual void v0e_006B02E0(); virtual void v0f_006B02E0(); virtual void v10_006B02E0(); virtual void v11_006B02E0();
    virtual void v12_006B02E0(); virtual void v13_006B02E0(); virtual void v14_006B02E0(); virtual void v15_006B02E0();
    virtual void v16_006B02E0(); virtual void v17_006B02E0(); virtual void v18_006B02E0(); virtual void v19_006B02E0();
    virtual void v1a_006B02E0(); virtual void v1b_006B02E0(); virtual void v1c_006B02E0(); virtual float Get74();
};
extern float g_magic_AB12C4_006B02E0;
inline int FloorInt_207_006B02E0(float d)
{
    float t = (d - 0.5f) + g_magic_AB12C4_006B02E0;
    int r = *(int *)&t - 0x4b400000;
    if (d == (float)(r + 1))
        r = r + 1;
    return r;
}
struct G207F_006B02E0 {
    char unknown_0x00[0x20]; G207V_006B02E0 *o; char unknown_0x24[0x7c]; float scale;
    static inline const int &Mn_006B02E0(const int &a, const int &b) { return b < a ? b : a; }
    static inline const int &Mx_006B02E0(const int &a, const int &b) { return a < b ? b : a; }
    int GetElevationIndex(float x, float y, bool up);
};
#pragma code_seg(".text$006B02E0")
int G207F_006B02E0::GetElevationIndex(float x, float y, bool up)
{
    float a = o->Get74();
    float b = o->Get34(x, y);
    int r;
    if (up)
    {
        r = FloorInt_207_006B02E0((a - b) * scale);
        int hi;
        hi = 15;
        return Mx_006B02E0(0, Mn_006B02E0(r, hi));
    }
    int r_s1 = FloorInt_207_006B02E0((b - a) * scale);
    int hi;
    hi = 15;
    return Mx_006B02E0(0, Mn_006B02E0(r_s1, hi));
}
#pragma code_seg()
