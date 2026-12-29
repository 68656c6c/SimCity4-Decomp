// flags: icl
// Origin: Gimex, the EA image library linked into the game: its reader of single MPEG pictures (intra macroblocks only).
// The functions, tables and escape codes have the structure of the reference decoder mpeg2decode of the MPEG Software
// Simulation Group (getblk.c, getpic.c, getvlc.c), which is distributed with source, free of charge, under a disclaimer of
// warranty and a note on patents. Written from the assembly; table names and branch order follow
// what is generally known of that decoder (no source was fetched or copied).

// Reads a big-endian number.
inline unsigned SwapBytes(unsigned value)
{
	return value << 24 | (value & 0xff00) << 8 | (value >> 8 & 0xff00) | value >> 24;
}

struct VLCtab_00A408E0 { signed char val, len; };
struct DCTtab_00A408E0 { signed char run, level, len; };

extern unsigned char *g_bitBuffer_BAF000;	// the coded picture
extern unsigned g_bitPos_BAF004;		// position in it, in bits
extern unsigned g_bitMask_BBE8A0[];		// (1 << n) - 1
extern int g_quantizerScale_B1D9E0;
extern int g_dcPrediction_BAFB20[3];		// Y, Cb, Cr
extern short g_block_BAF820[6][64];		// the coefficients of a macroblock: 4 Y, Cb, Cr
extern unsigned char g_intraQuantizer_B1D960[64];
extern unsigned char g_scan_B1D9A0[64];

extern VLCtab_00A408E0 MBAtab1_B1D850[16], MBAtab2_B1D780[104];
extern VLCtab_00A408E0 DClumtab0_B1D880[32], DClumtab1_B1D8C0[16];
extern VLCtab_00A408E0 DCchromtab0_B1D8E0[32], DCchromtab1_B1D920[32];
extern DCTtab_00A408E0 DCTtabnext_B1DDD8[12], DCTtab0_B1DA00[60], DCTtab0a_B1DAC0[252], DCTtab1_B1DDFC[8],
	DCTtab1a_B1DE14[8], DCTtab2_B1DE2C[16], DCTtab3_B1DE5C[16], DCTtab4_B1DE8C[16], DCTtab5_B1DEBC[16],
	DCTtab6_B1DEEC[16];

#define FLUSH_BITS(count) (g_bitPos_BAF004 += (count))

// The 32 bits from the byte that holds the next bit, moved down so that the next count (at most 25) bits are the lowest.
#define PEEK_BITS(count) \
	(SwapBytes(*reinterpret_cast<unsigned *>(g_bitBuffer_BAF000 + (g_bitPos_BAF004 >> 3))) >> ((0u - ((g_bitPos_BAF004 & 7) + (count))) & 31))

// The next count bits, without moving on.
inline int ShowBits(int count)
{
	return PEEK_BITS(count) & ((1 << count) - 1);
}

// The next count bits; moves on.
inline int GetBits(int count)
{
	int bits = ShowBits(count);
	FLUSH_BITS(count);
	return bits;
}

// The same for a count that is not a constant, with the mask from a table.
inline int GetVariableBits(int count)
{
	int bits = PEEK_BITS(count) & g_bitMask_BBE8A0[count];
	FLUSH_BITS(count);
	return bits;
}

#pragma code_seg(".text$00A408E0")
int GetMacroblockAddressIncrement_00A408E0()
{
	int code, increment = 0;

	while ((code = ShowBits(11)) < 24)
	{
		if (code != 15)			// not macroblock_stuffing
		{
			if (code == 8)		// macroblock_escape
				increment += 33;
			else
				return 1;
		}
		FLUSH_BITS(11);
	}
	if (code >= 1024)
	{
		FLUSH_BITS(1);
		return increment + 1;
	}
	if (code >= 128)
	{
		code >>= 6;
		FLUSH_BITS(MBAtab1_B1D850[code].len);
		return increment + MBAtab1_B1D850[code].val;
	}
	code -= 24;
	FLUSH_BITS(MBAtab2_B1D780[code].len);
	return increment + MBAtab2_B1D780[code].val;
}

#pragma code_seg(".text$00A409E0")
int GetLumaDC_00A409E0()
{
	int code, size, diff;

	code = ShowBits(5);
	if (code < 31)
	{
		size = DClumtab0_B1D880[code].val;
		FLUSH_BITS(DClumtab0_B1D880[code].len);
	}
	else
	{
		code = ShowBits(9) - 0x1f0;
		size = DClumtab1_B1D8C0[code].val;
		FLUSH_BITS(DClumtab1_B1D8C0[code].len);
	}
	if (size == 0)
		diff = 0;
	else
	{
		diff = GetVariableBits(size);
		if ((diff & (1 << (size - 1))) == 0)
			diff -= (1 << size) - 1;
	}
	return diff;
}

#pragma code_seg(".text$00A40AE0")
int GetChromaDC_00A40AE0()
{
	int code, size, diff;

	code = ShowBits(5);
	if (code < 31)
	{
		size = DCchromtab0_B1D8E0[code].val;
		FLUSH_BITS(DCchromtab0_B1D8E0[code].len);
	}
	else
	{
		code = ShowBits(10) - 0x3e0;
		size = DCchromtab1_B1D920[code].val;
		FLUSH_BITS(DCchromtab1_B1D920[code].len);
	}
	if (size == 0)
		diff = 0;
	else
	{
		diff = GetVariableBits(size);
		if ((diff & (1 << (size - 1))) == 0)
			diff -= (1 << size) - 1;
	}
	return diff;
}

// Reads the coefficients of an intra block in MPEG-1 syntax.
#pragma code_seg(".text$00A41050")
void GetMpeg1IntraBlock_00A41050(int comp)
{
	int i, j, val, sign;
	unsigned code;
	DCTtab_00A408E0 *tab;
	short *block = g_block_BAF820[comp];

	if (comp < 4)
		block[0] = (g_dcPrediction_BAFB20[0] += GetLumaDC_00A409E0()) << 3;
	else if (comp == 4)
		block[0] = (g_dcPrediction_BAFB20[1] += GetChromaDC_00A40AE0()) << 3;
	else
		block[0] = (g_dcPrediction_BAFB20[2] += GetChromaDC_00A40AE0()) << 3;

	for (i = 1; ; i++)
	{
		code = ShowBits(16);
		if (code >= 16384)
			tab = &DCTtabnext_B1DDD8[(code >> 12) - 4];
		else if (code >= 1024)
			tab = &DCTtab0_B1DA00[(code >> 8) - 4];
		else if (code >= 512)
			tab = &DCTtab1_B1DDFC[(code >> 6) - 8];
		else if (code >= 256)
			tab = &DCTtab2_B1DE2C[(code >> 4) - 16];
		else if (code >= 128)
			tab = &DCTtab3_B1DE5C[(code >> 3) - 16];
		else if (code >= 64)
			tab = &DCTtab4_B1DE8C[(code >> 2) - 16];
		else if (code >= 32)
			tab = &DCTtab5_B1DEBC[(code >> 1) - 16];
		else if (code >= 16)
			tab = &DCTtab6_B1DEEC[code - 16];
		else
			return;			// not a valid code

		FLUSH_BITS(tab->len);
		if (tab->run == 64)		// end of block
			return;
		if (tab->run == 65)		// escape
		{
			i += GetBits(6);
			val = GetBits(8);
			if (val == 0)
				val = GetBits(8);
			else if (val == 128)
				val = GetBits(8) - 256;
			else if (val > 128)
				val -= 256;
			if ((sign = (val < 0)) != 0)
				val = -val;
		}
		else
		{
			i += tab->run;
			val = tab->level;
			sign = GetBits(1);
		}
		if (i >= 64)
			return;

		j = g_scan_B1D9A0[i];
		val = (val * g_quantizerScale_B1D9E0 * g_intraQuantizer_B1D960[j]) >> 3;
		if (!sign)
			block[j] = val > 2047 ? 2047 : val;
		else
			block[j] = val > 2048 ? -2048 : -val;
	}
}

// The same in MPEG-2 syntax; altTable: intra_vlc_format.
#pragma code_seg(".text$00A41400")
void GetMpeg2IntraBlock_00A41400(int comp, int altTable)
{
	int i, j, val, sign;
	unsigned code;
	DCTtab_00A408E0 *tab;
	short *block = g_block_BAF820[comp];

	if (comp < 4)
		block[0] = (g_dcPrediction_BAFB20[0] += GetLumaDC_00A409E0()) << 3;
	else if (comp == 4)
		block[0] = (g_dcPrediction_BAFB20[1] += GetChromaDC_00A40AE0()) << 3;
	else
		block[0] = (g_dcPrediction_BAFB20[2] += GetChromaDC_00A40AE0()) << 3;

	for (i = 1; ; i++)
	{
		code = ShowBits(16);
		if (code >= 16384 && !altTable)
			tab = &DCTtabnext_B1DDD8[(code >> 12) - 4];
		else if (code >= 1024)
		{
			if (altTable)
				tab = &DCTtab0a_B1DAC0[(code >> 8) - 4];
			else
				tab = &DCTtab0_B1DA00[(code >> 8) - 4];
		}
		else if (code >= 512)
		{
			if (altTable)
				tab = &DCTtab1a_B1DE14[(code >> 6) - 8];
			else
				tab = &DCTtab1_B1DDFC[(code >> 6) - 8];
		}
		else if (code >= 256)
			tab = &DCTtab2_B1DE2C[(code >> 4) - 16];
		else if (code >= 128)
			tab = &DCTtab3_B1DE5C[(code >> 3) - 16];
		else if (code >= 64)
			tab = &DCTtab4_B1DE8C[(code >> 2) - 16];
		else if (code >= 32)
			tab = &DCTtab5_B1DEBC[(code >> 1) - 16];
		else if (code >= 16)
			tab = &DCTtab6_B1DEEC[code - 16];
		else
			return;			// not a valid code

		FLUSH_BITS(tab->len);
		if (tab->run == 64)		// end of block
			return;
		if (tab->run == 65)		// escape
		{
			i += GetBits(6);
			val = GetBits(12);
			if ((val & 2047) == 0)	// not a valid level
				return;
			if ((sign = (val >= 2048)) != 0)
				val = 4096 - val;
		}
		else
		{
			i += tab->run;
			val = tab->level;
			sign = GetBits(1);
		}
		if (i >= 64)
			return;

		j = g_scan_B1D9A0[i];
		val = (val * g_quantizerScale_B1D9E0 * g_intraQuantizer_B1D960[j]) >> 3;
		if (!sign)
			block[j] = val > 2047 ? 2047 : val;
		else
			block[j] = val > 2048 ? -2048 : -val;
	}
}

void lib1_A40FB0(short *block);			// inverse DCT

// Decodes a macroblock of an intra picture into g_block. isLast: no address increment follows.
#pragma code_seg(".text$00A41F30")
void GetIntraMacroblock_00A41F30(int isLast, int isMpeg2, int altTable)
{
	int i;

	if (!GetBits(1))			// macroblock_type: 1, or 01 with a new quantizer scale
	{
		if (GetBits(1))
			g_quantizerScale_B1D9E0 = GetBits(5);
	}
	for (i = 0; i < 6; i++)
	{
		int *coefs = reinterpret_cast<int *>(g_block_BAF820[i]);	// clears two at a time
			coefs[0] = coefs[1] = coefs[2] = coefs[3] = coefs[4] = coefs[5] = coefs[6] = coefs[7] =
			coefs[8] = coefs[9] = coefs[10] = coefs[11] = coefs[12] = coefs[13] = coefs[14] = coefs[15] =
			coefs[16] = coefs[17] = coefs[18] = coefs[19] = coefs[20] = coefs[21] = coefs[22] = coefs[23] =
			coefs[24] = coefs[25] = coefs[26] = coefs[27] = coefs[28] = coefs[29] = coefs[30] = coefs[31] = 0;
		if (!isMpeg2)
			GetMpeg1IntraBlock_00A41050(i);
		else
			GetMpeg2IntraBlock_00A41400(i, altTable);
		lib1_A40FB0(g_block_BAF820[i]);
	}
	if (!isLast)
		GetMacroblockAddressIncrement_00A408E0();
}
#pragma code_seg()
