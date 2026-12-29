// flags: vc6pp
typedef struct MssBandState_00872C00 {
    char pad_0x00[0x38];
    float ratio;
} MssBandState_00872C00;
typedef struct MssBand {
    char pad_0x00[0x1c];
    MssBandState_00872C00 state;
} MssBand;
extern "C" void Mss_873910(void *state, int mode);

#pragma code_seg(".text$00872C00")
extern "C" void Mss_872C00(MssBand *band, const int *values)
{
    float ratio = (float)(values[0] >> 8) * 2.0f / (values[1] >> 8);
    band->state.ratio = ratio;
    Mss_873910(&band->state, 2);
}
#pragma code_seg()
// submitted: noratheexplora; model GPT-6.3 Astra
