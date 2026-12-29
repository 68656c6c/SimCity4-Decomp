// flags: vc6pp
struct ReverbTap_0086F140 {
    unsigned char delay[2];   // big-endian
    signed char feedback;
    signed char damping;
};
struct ReverbConfig_0086F140 {
    char pad_0x00[2];
    char mode;
    char pad_0x03;
    unsigned char counts[3];
    unsigned char dampingScale;
    ReverbTap_0086F140 taps[1];
};
struct ReverbLine_0086F140 {
    int writeLeft;  // samples until the write position wraps
    int readLeft;   // samples until the read position wraps
    int size;
    void *buffer;
    float feedback;
    float feedForward;
    float state;
    float damping;      // state = state * damping + (input + output * feedback) * dampingGain; also written to the buffer
    float dampingGain;
};
typedef void (__cdecl *ConfigProc)(ReverbConfig_0086F140 *cfg);
typedef void (__cdecl *EffectProc)(int count);
extern "C" {
extern ConfigProc DAT_00b52890_0086F140;
extern EffectProc DAT_00b52894_0086F140;
extern char DAT_00b5288f_0086F140;
extern int DAT_00b52e20_0086F140[3];
extern ReverbLine_0086F140 DAT_00b52e68_0086F140[];
void __cdecl FUN_0086f2f0_0086F140();
void __cdecl FUN_0086f410_0086F140(ReverbConfig_0086F140 *cfg);
void __cdecl FUN_0086f620_0086F140(int count);
void __cdecl FUN_0086f480_0086F140(int count);
void __cdecl FUN_0086efb0_0086F140(unsigned int rate, ReverbConfig_0086F140 *cfg);
int __cdecl FUN_008723a0_0086F140(const void *p, int bytes);
int __cdecl FUN_0086f0e0_0086F140(unsigned int rate, int delay);
}
void *__cdecl FUN_00868a60_0086F140(int size);
void __cdecl FUN_008688b0_0086F140(void *dst, int size);

#pragma code_seg(".text$0086F140")
// Sets up the effect: mode 0 is a reverb of up to three stages of delay lines, mode 10 the configurable processor effect.
void __cdecl MIX_initreverb(unsigned int rate, ReverbConfig_0086F140 *cfg)
{
    FUN_0086f2f0_0086F140();
    DAT_00b52890_0086F140 = FUN_0086f410_0086F140;
    if (cfg->mode == 0)
        DAT_00b52894_0086F140 = FUN_0086f620_0086F140;
    else if (cfg->mode == 10) {
        FUN_0086efb0_0086F140(rate, cfg);
        DAT_00b52894_0086F140 = FUN_0086f480_0086F140;
        DAT_00b5288f_0086F140 = 1;
        return;
    }
    int tap = 0;
    for (int stage = 0; stage < 3; stage++)
    {
        DAT_00b52e20_0086F140[stage] = cfg->counts[stage];
        for (int line = 0; line < DAT_00b52e20_0086F140[stage]; line++)
        {
            DAT_00b52e68_0086F140[tap].damping = cfg->taps[tap].damping / 127.0f;
            DAT_00b52e68_0086F140[tap].dampingGain = 1.0f - DAT_00b52e68_0086F140[tap].damping;
            DAT_00b52e68_0086F140[tap].damping = (cfg->dampingScale + 100) * DAT_00b52e68_0086F140[tap].damping / 350.0f;
            DAT_00b52e68_0086F140[tap].dampingGain = (cfg->dampingScale + 100) * DAT_00b52e68_0086F140[tap].dampingGain / 350.0f;
            DAT_00b52e68_0086F140[tap].feedback = cfg->taps[tap].feedback / 127.0f;
            DAT_00b52e68_0086F140[tap].feedForward = -DAT_00b52e68_0086F140[tap].feedback;
            int size = FUN_0086f0e0_0086F140(rate, FUN_008723a0_0086F140(cfg->taps[tap].delay, 2));
            DAT_00b52e68_0086F140[tap].buffer = FUN_00868a60_0086F140(size * 4);
            FUN_008688b0_0086F140(DAT_00b52e68_0086F140[tap].buffer, size * 4);
            DAT_00b52e68_0086F140[tap].writeLeft = 0;
            DAT_00b52e68_0086F140[tap].state = 0;
            DAT_00b52e68_0086F140[tap].size = size;
            DAT_00b52e68_0086F140[tap].readLeft = size;
            tap++;
        }
    }
    FUN_0086f410_0086F140(cfg);
    DAT_00b5288f_0086F140 = 2;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
