//@@block 00664BD0
struct G140K_Pk { int ComputeColor_00664BD0(const float *c, float t, float s); };
#pragma code_seg(".text$00664BD0")
int G140K_Pk::ComputeColor_00664BD0(const float *c, float t, float s)
{
    float f = (1.0f - t) * s;
    int a = (int)((c[1] * t + f) * 255.0f + 0.5f);
    int b = (int)(c[0] * 255.0f + 0.5f);
    int d = (int)((c[2] * t + f) * 255.0f + 0.5f);
    int e = (int)((c[3] * t + f) * 255.0f + 0.5f);
    return e + (d + (a + b * 256) * 256) * 256;
}
#pragma code_seg()





