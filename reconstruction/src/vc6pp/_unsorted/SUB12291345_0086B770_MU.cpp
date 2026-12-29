// flags: vc6pp
// Sound layer: sets the low-pass cutoff of every speaker as a fraction of half the sample rate; 1.0 or more removes the filters.
struct LowPassSettings_0086B770 {
    int cutoff;
    int sampleRate;
    int gain;
};
struct LowPassFilter_0086B770 {
    int field_0x00;
    int field_0x04;
    LowPassFilter_0086B770* next;
    char pad_0x0c[0x1c];
};
extern unsigned char DAT_00b52885_0086B770;   // number of speakers
extern unsigned short DAT_00b5093a_0086B770;  // output sample rate
extern LowPassFilter_0086B770* DAT_00b529f8_0086B770[];
void* FUN_00868a60_0086B770(int size);
void FUN_00868b80_0086B770(void* block);
void FUN_0086f3a0_0086B770(LowPassFilter_0086B770* filter);
void FUN_0086f3d0_0086B770(LowPassFilter_0086B770* filter, LowPassSettings_0086B770* settings);
#pragma code_seg(".text$0086B770")
void G196F_0086B770(float cutoff)
{
    LowPassSettings_0086B770 settings = {0};
    for (int i = 0; i < DAT_00b52885_0086B770; i++) {
        if (cutoff < 1.0f) {
            if (DAT_00b529f8_0086B770[i] == 0) {
                DAT_00b529f8_0086B770[i] = static_cast<LowPassFilter_0086B770*>(FUN_00868a60_0086B770(sizeof(LowPassFilter_0086B770)));
                FUN_0086f3a0_0086B770(DAT_00b529f8_0086B770[i]);
                DAT_00b529f8_0086B770[i]->next = 0;
            }
            settings.sampleRate = DAT_00b5093a_0086B770 << 8;
            settings.cutoff = static_cast<int>(DAT_00b5093a_0086B770 * cutoff) << 7;
            settings.gain = 0x100;
            FUN_0086f3d0_0086B770(DAT_00b529f8_0086B770[i], &settings);
        } else if (DAT_00b529f8_0086B770[i] != 0) {
            FUN_00868b80_0086B770(DAT_00b529f8_0086B770[i]);
            DAT_00b529f8_0086B770[i] = 0;
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
