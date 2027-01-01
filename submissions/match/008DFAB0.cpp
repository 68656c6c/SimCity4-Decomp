// Per-byte multiplicative blend of a packed colour word (in place) with a colour argument (/O2).
// Names inferred.
typedef unsigned int uint32_t;

#pragma code_seg(".text$008DFAB0")
void Blend4Byte(uint32_t *pixel, uint32_t c)
{
	uint32_t v = *pixel;
	uint32_t r = ((c & 0xff) + 1) * (v & 0xff) >> 8;
	c >>= 8;
	v >>= 8;
	r |= ((c & 0xff) + 1) * (v & 0xff) & 0xff00;
	c >>= 8;
	uint32_t w = v >> 8;
	// codegen-only: the test with equal arms. cl merges the arms and drops the test; without it r and c change registers.
	// Found by trial, known only from the bytes
	if (c && v)
		r |= (((c & 0xff) + 1) * (w & 0xff) & 0xff00) << 8;
	else
		r |= (((c & 0xff) + 1) * (w & 0xff) & 0xff00) << 8;
	r |= ((((c >> 8 & 0xff) + 1) * (w >> 8 & 0xff)) >> 8) << 24;
	*pixel = r;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: 68656c6c; model claude-opus-5-6
