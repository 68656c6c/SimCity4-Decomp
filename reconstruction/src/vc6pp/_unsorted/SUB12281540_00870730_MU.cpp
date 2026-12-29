// flags: vc6pp
struct MssFilt_00870730 { char pad_0x00[0x34]; float rate; };   // TODO(layout)
struct MssObj_00870730 { char pad_0x00[0x1c]; MssFilt_00870730 filt; };
void __cdecl FUN_00873910_00870730(void *p, int n);
#pragma code_seg(".text$00870730")
void __cdecl FUN_00870730(MssObj_00870730 *o, int *p)
{
	o->filt.rate = (float)(p[0] >> 7) / (p[1] >> 8);
	FUN_00873910_00870730(&o->filt, 3);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
