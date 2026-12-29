// flags: vc6pp
// Origin: EA sound library (SNDSYS/AEMS), inferred; written from the binary, names inferred unless noted.
struct MssFirFilter_00872B20 {
	char pad_0x00[0x34];
	float low;               // +0x34 cutoffs as a fraction of the Nyquist frequency
	float high;              // +0x38
};
struct MssBandPass_00872B20 {
	char pad_0x00[0x1c];
	MssFirFilter_00872B20 fir;        // +0x1c
};
struct MssBandParams_00872B20 { int low, high, rate; };       // Hz in 24.8 fixed point

enum { BAND_PASS = 4 };
void __cdecl MssDesignFir_00872B20(MssFirFilter_00872B20 *fir, int mode);   // 0x00873910

// Sets the cutoff frequencies of a band-pass filter and computes its taps.
#pragma code_seg(".text$00872B20")
void __cdecl MssSetBandPass_00872B20(MssBandPass_00872B20 *filter, MssBandParams_00872B20 *params)
{
	int low = params->low >> 7;
	int high = params->high >> 7;
	int rate = params->rate >> 8;
	filter->fir.low = (float)low / rate;
	filter->fir.high = (float)high / rate;
	MssDesignFir_00872B20(&filter->fir, BAND_PASS);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
