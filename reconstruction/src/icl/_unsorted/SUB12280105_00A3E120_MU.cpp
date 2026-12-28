// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (DCT picture encoder, names inferred).
extern unsigned g_bitpos_00A3E120;
extern int g_acc_00A3E120;
extern int g_idx_00A3E120;
extern unsigned char *g_buf_00A3E120;
extern float g_block[6][8][8];
extern int g_blkout[6][64];
extern unsigned char g_qtab_00A3E120[64];
void lib_A3DF80_00A3E120(int pictureType, int macroblockType);  // writes the code of the type
void lib_A3DCA0_00A3E120(int increment);
void lib_A3BA50_00A3E120(float *in, int *out);
void lib_A3D080_00A3E120(int *in, int *out, int shift, unsigned char *table, int scale);
void lib_A3D2D0_00A3E120(int *block, int index);
__forceinline void putbits_00A3E120(int code, int len)
{
	unsigned mask = 1 << (len - 1);
	int i;
	for (i = 0; i < len; i++) {
		g_acc_00A3E120 *= 2;
		if (code & mask)
			g_acc_00A3E120 |= 1;
		mask >>= 1;
		g_bitpos_00A3E120++;
		if (g_bitpos_00A3E120 == 8) {
			g_buf_00A3E120[g_idx_00A3E120++] = (unsigned char)g_acc_00A3E120;
			g_bitpos_00A3E120 = 0;
		}
	}
}
#pragma code_seg(".text$00A3E120")
// Writes one macroblock: its type, followed by the quantiser scale for the first one of a picture and by the address increment 1 for
// the others, then its six blocks.
void lib_A3E120_00A3E120(int first, int scale)
{
	int i;

	if (first) {
		lib_A3DF80_00A3E120(1, 17);
		putbits_00A3E120(scale, 5);
	} else {
		lib_A3DF80_00A3E120(1, 1);
		lib_A3DCA0_00A3E120(1);
	}
	for (i = 0; i < 6; i++) {
		lib_A3BA50_00A3E120(g_block[i][0], g_blkout[i]);
		lib_A3D080_00A3E120(g_blkout[i], g_blkout[i], 0, g_qtab_00A3E120, scale * 2);
		lib_A3D2D0_00A3E120(g_blkout[i], i);
	}
}
// submitted: alfrothull; model claude-opus-5-6
