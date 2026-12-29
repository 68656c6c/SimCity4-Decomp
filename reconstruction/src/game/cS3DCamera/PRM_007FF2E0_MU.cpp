//@@block 007FF2E0

struct gm1336_Cam7FF2E0_007FF2E0 { char pad_0xad[0x17c]; int n; int f180; float a184, a188, a18c, a190, a194, a198;
    int SetOrtho(float a_, float b_, float c_, float d_, float e_, float f_); };
#pragma code_seg(".text$007FF2E0")
int gm1336_Cam7FF2E0_007FF2E0::SetOrtho(float a_, float b_, float c_, float d_, float e_, float f_)
{
    f180 = 1;
    a18c = a_;
    a190 = b_;
    a198 = c_;
    a194 = d_;
    a184 = e_;
    a188 = f_;
    n++;
    return 1;
}
#pragma code_seg()
