// flags: vc6pp
// Sound library: sample-rate conversion stage (names inferred).
// Sample-rate converting stage: selects the resampler for the CPU and clears the filter history.
struct MssRateReader_00873790;
typedef int (__cdecl *StageProc)(MssRateReader_00873790 *reader, int count, float *scratch, float *dst, int flag);
typedef void (__cdecl *ResampleProc)(int count, float *src, float *dst, int *pos, unsigned int *frac, int step, unsigned int rate);

struct MssRateReader_00873790
{
    StageProc proc;             // 0x00
    int f04;                    // 0x04
    char pad_0x08[0x18];
    int position;               // 0x20  16.16
    ResampleProc resample;      // 0x24
    short started;              // 0x28
    short lead;                 // 0x2a
    float history[4];            // 0x2c  last four input samples
};

int __cdecl MssRateRead_00873580_00873790(MssRateReader_00873790 *reader, int count, float *scratch, float *dst, int flag);
void __cdecl FUN_00873db0_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00873ea0_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_008740a0_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874340_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874410_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);
void __cdecl FUN_00874510_00873790(int, float *, float *, int *, unsigned int *, int, unsigned int);

#pragma code_seg(".text$00873790")
void __cdecl MssRateInit_00873790(MssRateReader_00873790 *reader, unsigned char cpuCaps, int highQuality)
{
    reader->f04 = 0;
    reader->position = 0;
    reader->started = 0;
    reader->lead = 0;
    reader->proc = MssRateRead_00873580_00873790;
    if (highQuality == 0)
    {
        if (cpuCaps & 2)
            reader->resample = FUN_00874510_00873790;
        else if (cpuCaps & 4)
            reader->resample = FUN_00874410_00873790;
        else
            reader->resample = FUN_00874340_00873790;
    }
    else
    {
        reader->lead = 1;
        if (cpuCaps & 2)
            reader->resample = FUN_008740a0_00873790;
        else if (cpuCaps & 4)
            reader->resample = FUN_00873ea0_00873790;
        else
            reader->resample = FUN_00873db0_00873790;
    }
    float *sample = reader->history;
    for (int left = 4; left != 0; left--)
        *sample++ = 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
