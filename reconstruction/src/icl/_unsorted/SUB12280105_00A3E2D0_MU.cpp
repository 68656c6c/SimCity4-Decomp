// flags: icl
// Origin: Gimex, the EA image library that is linked into the game (DCT picture encoder, names inferred).
extern unsigned g_bitpos_00A3E2D0;	// bits already in g_acc (0..7)
extern int g_acc_00A3E2D0;		// bits of the byte being built
extern int g_idx_00A3E2D0;		// next byte of g_buf
extern unsigned char *g_buf_00A3E2D0;	// output
extern int g_dcPredY_00A3E2D0;		// previous DC value of the four luminance blocks
extern int g_dcPredC_00A3E2D0[2];	// the same for Cb and Cr
extern int g_dctReady_00A3E2D0;		// the DCT constants are computed

struct PictureHeader_00A3E2D0 {
	unsigned short magic;		// 'GM'
	unsigned char mbWidth;		// in macroblocks of 16 pixels
	unsigned char mbHeight;
	unsigned size : 20;		// of the whole picture with this header, in bytes
	unsigned alphaMode : 2;		// 0: 8 bits per pixel, 1: 4 bits
	unsigned quant : 5;
	unsigned hasAlpha : 5;
};

void lib_A3E040_00A3E2D0();
void lib_A3CC60_00A3E2D0(const unsigned *src, int pitch, int block, int chromaRow, int chromaCol);
void lib_A3E120_00A3E2D0(int first, int quant);

// Appends the low len bits of code to the output, highest bit first.
__forceinline void putbits_00A3E2D0(int code, int len)
{
	unsigned mask = 1 << (len - 1);
	int i;
	for (i = 0; i < len; i++) {
		g_acc_00A3E2D0 *= 2;
		if (code & mask)
			g_acc_00A3E2D0 |= 1;
		mask >>= 1;
		g_bitpos_00A3E2D0++;
		if (g_bitpos_00A3E2D0 == 8) {
			g_buf_00A3E2D0[g_idx_00A3E2D0++] = (unsigned char)g_acc_00A3E2D0;
			g_bitpos_00A3E2D0 = 0;
		}
	}
}

__forceinline void initbits_00A3E2D0(unsigned char *dst)
{
	g_buf_00A3E2D0 = dst;
	g_acc_00A3E2D0 = 0;
	g_idx_00A3E2D0 = 0;
	g_bitpos_00A3E2D0 = 0;
}

__forceinline int bitcount_00A3E2D0()	// bits written so far
{
	return g_idx_00A3E2D0 * 8 + g_bitpos_00A3E2D0;
}

// Computes the constants and the scale table of the forward DCT, once.
__forceinline void initDct_00A3E2D0()
{
	lib_A3E040_00A3E2D0();
	g_dctReady_00A3E2D0 = 1;
}

// Compresses a 32-bit picture (EA's intra-frame DCT codec) and returns the size in bytes.
// The width and height are rounded up to whole macroblocks, which are coded column by column. The rows of a
// macroblock are read width pixels apart (the rounded width), but the macroblocks and the alpha rows by stride.
#pragma code_seg(".text$00A3E2D0")
int lib_A3E2D0_00A3E2D0(const unsigned *src, unsigned char *dst, int width, int height, int stride /* bytes */, int hasAlpha,
	int quant, int alphaMode)
{
	int first;	// the next macroblock is the first one: it carries the quantiser
	int x, y, n;
	PictureHeader_00A3E2D0 *header;
	if (!g_dctReady_00A3E2D0)
		initDct_00A3E2D0();
	width = (width + 15) & ~15;
	height = (height + 15) & ~15;
	initbits_00A3E2D0(dst);
	putbits_00A3E2D0(0, 32);		// room for the header
	putbits_00A3E2D0(0, 32);
	g_dcPredY_00A3E2D0 = g_dcPredC_00A3E2D0[0] = g_dcPredC_00A3E2D0[1] = 0;
	first = 1;
	for (x = 0; x < width; x += 16) {
		for (y = 0; y < height; y += 16) {
			const unsigned *p = src + (stride >> 2) * y + x;
			lib_A3CC60_00A3E2D0(p, width, 0, 0, 0);
			lib_A3CC60_00A3E2D0(p + 8, width, 1, 0, 4);
			lib_A3CC60_00A3E2D0(p + width * 8, width, 2, 4, 0);
			lib_A3CC60_00A3E2D0(p + width * 8 + 8, width, 3, 4, 4);
			lib_A3E120_00A3E2D0(first, quant);
			first = 0;
		}
	}
	if (g_bitpos_00A3E2D0)		// end code, byte aligned
		putbits_00A3E2D0(0, 8 - g_bitpos_00A3E2D0);
	putbits_00A3E2D0(0x134, 32);
	for (n = bitcount_00A3E2D0() / 8; n & 15; n++)	// 16-byte aligned alpha plane
		putbits_00A3E2D0(0, 8);
	if (hasAlpha & 1) {
		for (y = 0; y < height; y++) {
			const unsigned char *row = (const unsigned char *)(src + (stride >> 2) * y);
			for (x = 0; x < width; x++) {
				if (alphaMode == 0)
					putbits_00A3E2D0(row[x * 4 + 3], 8);
				else if (alphaMode == 1)
					putbits_00A3E2D0((unsigned)row[x * 4 + 3] >> 4, 4);
			}
		}
	}
	putbits_00A3E2D0(0, 32);
	putbits_00A3E2D0(0, 32);
	putbits_00A3E2D0(0, 32);
	putbits_00A3E2D0(0, 32);
	n = (bitcount_00A3E2D0() + 7) / 8;
	header = (PictureHeader_00A3E2D0 *)dst;
	header->magic = 'MG';
	header->size = n;
	header->hasAlpha = hasAlpha;
	header->alphaMode = alphaMode;
	header->quant = quant;
	header->mbWidth = width >> 4;
	header->mbHeight = height >> 4;
	return n;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
