// flags: vc6pp
// Miles Sound System: sets the playback rate of a streamed-PCM reader, limited to 0.5 .. 2.0 (names inferred).
struct MSSREAD_008702C0 {
	char pad_0x00[0x24];
	float rate;
};
#pragma code_seg(".text$008702C0")
void MssSetRate_008702C0(MSSREAD_008702C0 *s, int v)
{
	float f = v * 0.000244140625f;
	s->rate = f;
	if (f < 0.5)
		s->rate = 0.5f;
	else if (f > 2.0)
		s->rate = 2.0f;
}

#pragma code_seg()
