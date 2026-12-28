// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (DCT picture encoder, names inferred).
struct HEnt_00A3DCA0 { unsigned char code; signed char len; };
extern HEnt_00A3DCA0 g_mbIncrement_00A3DCA0[33];	// codes for increments 1..33
extern unsigned g_bitpos_00A3DCA0;	// bits already in g_acc (0..7)
extern int g_acc_00A3DCA0;		// bits of the byte being built
extern int g_idx_00A3DCA0;		// next byte of g_buf
extern unsigned char *g_buf_00A3DCA0;	// output

// Appends the low len bits of code to the output, highest bit first.
__forceinline void putbits_00A3DCA0(int code, int len)
{
	unsigned mask = 1 << (len - 1);
	int i;
	for (i = 0; i < len; i++) {
		g_acc_00A3DCA0 *= 2;
		if (code & mask)
			g_acc_00A3DCA0 |= 1;
		mask >>= 1;
		g_bitpos_00A3DCA0++;
		if (g_bitpos_00A3DCA0 == 8) {
			g_buf_00A3DCA0[g_idx_00A3DCA0++] = (unsigned char)g_acc_00A3DCA0;
			g_bitpos_00A3DCA0 = 0;
		}
	}
}

// Writes a macroblock address increment: an 11-bit escape for every 33 above 33, then the code of the rest.
#pragma code_seg(".text$00A3DCA0")
void lib_A3DCA0_00A3DCA0(int increment)
{
	while (increment > 33) {
		putbits_00A3DCA0(8, 11);
		increment -= 33;
	}
	putbits_00A3DCA0(g_mbIncrement_00A3DCA0[increment - 1].code, g_mbIncrement_00A3DCA0[increment - 1].len);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
