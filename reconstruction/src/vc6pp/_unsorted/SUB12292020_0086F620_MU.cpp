// flags: vc6pp
// Origin: EA sound library (SNDSYS/AEMS), inferred; written from the binary, names inferred unless noted.
// Reverb mode 0: runs up to three stages of delay lines over the reverb buffers and
// adds the result to every output channel except the low frequency one. Off after 3000 silent buffers.
struct ReverbLine_0086F620 {
	int writeLeft;    // 0x00: samples until the write position wraps
	int readLeft;   // 0x04: samples until the read position wraps
	int size;        // 0x08
	int pad_0x0c[6];
};
extern "C" {
extern int DAT_00b53c20_0086F620;                  // buffers since the last input
extern int DAT_00b52e20_0086F620[3];               // lines per stage
extern ReverbLine_0086F620 DAT_00b52e68_0086F620[];
extern float DAT_00b53020_0086F620[256];
extern float DAT_00b53420_0086F620[256];
extern float DAT_00b53820_0086F620[256];
extern unsigned char DAT_00b52885_0086F620;
extern void *DAT_00b529c0_0086F620[];
extern void (__cdecl *DAT_00b52a7c)(int count, float level, float *src, void *dst);
void __cdecl FUN_00872d00_0086F620(ReverbLine_0086F620 *line, int count, float *in, float *out);
void __cdecl FUN_008688b0_0086F620(void *dst, int bytes);
}
#pragma code_seg(".text$0086F620")
extern "C" void __cdecl FUN_0086f620(int samples)
{
	int stage, j, i;
	DAT_00b53c20_0086F620++;
	int lineIndex = 0;
	float *in = DAT_00b53020_0086F620;
	float *out = DAT_00b53020_0086F620;
	if (DAT_00b53c20_0086F620 >= 3000)
		return;
	for (stage = 0; stage < 3; stage++) {
		for (j = 0; j < DAT_00b52e20_0086F620[stage]; j++) {
			if (stage == 1) {
				if (j == 0)
					out = DAT_00b53420_0086F620;
				else if (j == 1)
					in = DAT_00b53420_0086F620;
			} else if (stage == 2) {
				if (j == 0) {
					in = DAT_00b53020_0086F620;
					out = DAT_00b53820_0086F620;
				} else if (j == 1)
					in = DAT_00b53820_0086F620;
			}
			ReverbLine_0086F620 *line = &DAT_00b52e68_0086F620[lineIndex];
			int left = samples;
			while (left > 0) {
				int run = left;
				if (line->writeLeft <= 0)
					line->writeLeft = line->size;
				if (line->readLeft <= 0)
					line->readLeft = line->size;
				if (line->writeLeft < run)
					run = line->writeLeft;
				if (line->readLeft < run)
					run = line->readLeft;
				FUN_00872d00_0086F620(line, run, in + (samples - left), out + (samples - left));
				left -= run;
				line->writeLeft -= run;
				line->readLeft -= run;
			}
			lineIndex++;
		}
	}
	for (i = 0; i < DAT_00b52885_0086F620; i++) {
		if (i == 5)   // low frequency channel
			continue;
		if ((i & 1) && DAT_00b52e20_0086F620[1])
			DAT_00b52a7c(samples, 1.0f, DAT_00b53820_0086F620, DAT_00b529c0_0086F620[i]);
		else if (DAT_00b52e20_0086F620[2])
			DAT_00b52a7c(samples, 1.0f, DAT_00b53420_0086F620, DAT_00b529c0_0086F620[i]);
		else
			DAT_00b52a7c(samples, 1.0f, DAT_00b53020_0086F620, DAT_00b529c0_0086F620[i]);
	}
	FUN_008688b0_0086F620(DAT_00b53020_0086F620, samples * 4);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
