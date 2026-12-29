// flags: vc6pp
struct LowPassFilter_00870530 { int pad_0x00; void (*stop)(LowPassFilter_00870530 *); char pad_0x08[0x10]; unsigned short priority; };
struct LowPassSettings_00870530 { int cutoff, sampleRate, gain; };
struct Channel_00870530 { char pad_0x00[0x30]; LowPassFilter_00870530 *processors; char pad_0x34[0x14]; LowPassFilter_00870530 *filter; int pad_0x4c; };
extern Channel_00870530 *g_b52a78_00870530;
extern unsigned short g_b5093a_00870530;     // output sample rate
void *FUN_00868a60_00870530(int bytes);
void FUN_00868b80_00870530(void *block);
void FUN_0086f3a0_00870530(LowPassFilter_00870530 *filter);
void FUN_0086d140_00870530(LowPassFilter_00870530 **head, LowPassFilter_00870530 *filter);
void FUN_0086d190_00870530(LowPassFilter_00870530 **head, LowPassFilter_00870530 *filter);
void FUN_0086f3d0_00870530(LowPassFilter_00870530 *filter, LowPassSettings_00870530 *settings);
#pragma code_seg(".text$00870530")
// Sets the cutoff of a channel's filter as a fraction of half the sample rate (the Nyquist frequency);
// 1 or more removes the filter.
void MssSetDriverFilter_00870530(int index, float cutoff)
{
    Channel_00870530 *channel = &g_b52a78_00870530[index];
    LowPassSettings_00870530 settings;
    if (cutoff < 1.0f) {
        if (!channel->filter) {
            channel->filter = (LowPassFilter_00870530 *)FUN_00868a60_00870530(0x28);
            channel->filter->stop = 0;
            channel->filter->priority = 0x28;
            FUN_0086f3a0_00870530(channel->filter);
            FUN_0086d140_00870530(&channel->processors, channel->filter);
        }
        int rate = g_b5093a_00870530;
        settings.sampleRate = rate << 8;
        settings.cutoff = (int)(rate * cutoff) << 7;
        settings.gain = 0x100;
        FUN_0086f3d0_00870530(channel->filter, &settings);
    } else if (channel->filter) {
        FUN_0086d190_00870530(&channel->processors, channel->filter);
        FUN_00868b80_00870530(channel->filter);
        channel->filter = 0;
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
