// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// Miles Sound System: resonance filter (names inferred).
struct Res_00872A30 { char p0[0x1c]; int rate; float freq; float bandwidth; float r; float k; float gain; };
float FUN_00873d20_00872A30(float x);
float FUN_00873ca0_00872A30(float x);
#pragma code_seg(".text$00872A30")
void MssResonateInit_00872A30(Res_00872A30 *s, int *p)
{
	// 24.8 fixed point: frequency, sample rate, bandwidth, gain
	int freq = p[0] >> 8;
	int rate = p[1] >> 8;
	int width = p[2] >> 8;
	float g = p[3] * 0.00390625f;
	s->rate = rate;
	s->freq = (float)freq;
	s->bandwidth = (float)width;
	s->r = 1.0f - s->bandwidth * 3.1415927f / (float)rate;
	float r2 = s->r * s->r;
	s->k = FUN_00873d20_00872A30(s->freq * 6.2831855f / (float)rate) * ((s->r + s->r) / (r2 + 1.0f));
	s->gain = FUN_00873ca0_00872A30(-(s->k * s->k)) * (1.0f - r2) * g;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
