// flags: vc6pp
struct LowPassFilter_0086D2B0 {              // 0x28 bytes, starts with the processor list node
	char pad_0x00[0x18];
	unsigned short priority;             // +0x18 the processor list is sorted by this
	char pad_0x1a[0x28 - 0x1a];
};
struct DriverEntry_0086D2B0 {
	char pad_0x00[0x14];
	LowPassFilter_0086D2B0 *lowPass;         // +0x14
	char pad_0x18[0xd4 - 0x18];
	LowPassFilter_0086D2B0 *processors;      // +0xd4 list head
	char pad_0xd8[0x104 - 0xd8];
};
struct SndVoice_0086D2B0 {
	char pad_0x00[0x1c];
	unsigned short rate;        // +0x1c sample rate
	char pad_0x1e[0x80 - 0x1e];
};
struct MssHandle_0086D2B0 {
	short pad_0x00;
	short voice;                // +0x02
};
struct LowPassSettings_0086D2B0 { int cutoff, sampleRate, gain; };   // 24.8 fixed point

extern DriverEntry_0086D2B0 *g_b50900_0086D2B0;
extern SndVoice_0086D2B0 *g_b50ae4_0086D2B0;

void *FUN_00868a60_0086D2B0(int bytes);
void FUN_00868b80_0086D2B0(void *block);
void FUN_0086f3a0_0086D2B0(LowPassFilter_0086D2B0 *filter);
void FUN_0086d140_0086D2B0(LowPassFilter_0086D2B0 **head, LowPassFilter_0086D2B0 *filter);
void FUN_0086d190_0086D2B0(LowPassFilter_0086D2B0 **head, LowPassFilter_0086D2B0 *filter);
void FUN_0086f3d0_0086D2B0(LowPassFilter_0086D2B0 *filter, LowPassSettings_0086D2B0 *settings);

// Sets the cutoff frequency of the low-pass filter of a voice. At or above half the voice's sample rate the filter is removed.
#pragma code_seg(".text$0086D2B0")
void FUN_0086d2b0_0086D2B0(MssHandle_0086D2B0 *handle, int cutoff)
{
	LowPassSettings_0086D2B0 settings = { 0 };
	SndVoice_0086D2B0 *voice = &g_b50ae4_0086D2B0[handle->voice];
	DriverEntry_0086D2B0 *driver = &g_b50900_0086D2B0[handle->voice];
	if (cutoff / (voice->rate * 0.5f) < 1.0f) {
		if (!driver->lowPass) {
			driver->lowPass = (LowPassFilter_0086D2B0 *)FUN_00868a60_0086D2B0(sizeof(LowPassFilter_0086D2B0));
			FUN_0086f3a0_0086D2B0(driver->lowPass);
			driver->lowPass->priority = 2;
			FUN_0086d140_0086D2B0(&driver->processors, driver->lowPass);
		}
		settings.cutoff = cutoff << 8;
		settings.sampleRate = voice->rate << 8;
		settings.gain = 0x100;
		FUN_0086f3d0_0086D2B0(driver->lowPass, &settings);
	} else if (driver->lowPass) {
		FUN_0086d190_0086D2B0(&driver->processors, driver->lowPass);
		FUN_00868b80_0086D2B0(driver->lowPass);
		driver->lowPass = 0;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
