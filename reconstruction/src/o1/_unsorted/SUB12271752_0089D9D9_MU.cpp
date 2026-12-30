// flags: o1
// Origin: Type Solutions T2K font scaler, t2k.c (names inferred).
// The scaler object: new transformation, release, glyph loading and rendering, embedded bitmaps, deletion.
// The helpers are file-static, with register arguments in the original.
#include <setjmp.h>
#include <string.h>
#pragma intrinsic(memset)
typedef unsigned long uint32;
struct tsiMemObject {
	uint32 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32 stamp2; uint32 stamp3;
};
struct tBitSet                 // one bit per glyph, for the size given
{
	tsiMemObject *mem;
	long xPpem, yPpem;                 // the size the bits were made for, -1: none
	long size;                         // +0x0C, bytes of both halves
	unsigned char *noRowDropout;       // +0x10, first half
	unsigned char *noColumnDropout;    // +0x14, second half
};
struct AxisScale               // how font units become 26.6 pixels
{
	short factor;                      // +0x00
	short shift;                       // +0x02
	long divisor;                      // +0x04
	long rounding;                     // +0x08
	long fixedScale;                   // +0x0C
	short mode;                        // +0x10 (0 shift, 1 divide, 2 multiply)
};
struct FontHeader              // the 'head' table
{
	char pad_0x0[0x32];
	unsigned short lowestRecPPEM;      // +0x32
	char pad_0x34[0x38 - 0x34];
	short glyphDataFormat;             // +0x38
};
struct Hints                   // hinting context, 008A6CF5
{
	char pad_0x0[0x7c];
	unsigned long flags;               // +0x7C
};
struct Type1Font
{
	char pad_0x0[0x114];
	long blueValues[14];               // +0x114
	long blueValueCount;               // +0x14C
	long blueFuzz;                     // +0x150
	long blueShift;                    // +0x154
	long blueScale;                    // +0x158
	long stemSnapH[12];                // +0x15C
	long stemSnapHCount;               // +0x18C
	long stemSnapV[12];                // +0x190
	long stemSnapVCount;               // +0x1C0
	long standardHW;                   // +0x1C4
	long standardVW;                   // +0x1C8
	char pad_0x1cc[0x204 - 0x1cc];
	long m00, m01, m10, m11;           // +0x204, font matrix
	char pad_0x214[0x220 - 0x214];
	long f220;                         // +0x220
};
// TODO(layout): cached glyph bitmap record (fields named by offset)
struct GlyphEntry {
	void *bits;                     // +0x00
	long f04;
	unsigned short glyphIndex;      // +0x08
	unsigned short size1;           // +0x0a
	unsigned short size2;           // +0x0c
	char pad_0x0e[5];
	unsigned char flags;            // +0x13
	char pad_0x14[2];
	unsigned short f16;             // +0x16
	unsigned short f18;             // +0x18
	short f1a;                      // +0x1a
	short f1c;                      // +0x1c
	unsigned short f1e;             // +0x1e
	short f20;                      // +0x20
	short f22;                      // +0x22
	unsigned short f24;             // +0x24
	short pad_0x26;
	long f28;                       // +0x28
	void *f2c;                      // +0x2c
	unsigned char *baseAddr;        // +0x30
	unsigned long size;             // +0x34
};
struct GlyphCache { char pad_0x0[0xc]; GlyphEntry entry; };
struct Font
{
	void *dir;                         // +0x00
	char pad_0x4[0x20 - 0x4];
	Type1Font *type1;                  // +0x20
	GlyphCache *bitmapTable;           // +0x24, made from the EBLC or bloc table
	void *bitmapScaleTable;            // +0x28, made from the EBSC table
	long f2c;                          // +0x2C
	Hints *hints;                      // +0x30
	void *type1Hints;                  // +0x34
	char pad_0x38[0x3c - 0x38];
	FontHeader *head;                  // +0x3C
	char pad_0x40[0x78 - 0x40];
	short underlinePosition;           // +0x78
	char pad_0x7a[0x84 - 0x7a];
	long xPpem, yPpem;                 // +0x84
	void *f8c;                         // +0x8C
	char pad_0x90[0xa8 - 0x90];
	long xScale;                       // +0xA8
	long yScale;                       // +0xAC
	long fb0;                          // +0xB0
	long pad_0xb4;
	long fb8;                          // +0xB8
	long fbc;                          // +0xBC
	char pad_0xc0[0xd0 - 0xc0];
	long numGlyphs;                    // +0xD0
};
struct Glyph
{
	char pad_0x0[0xc - 0x0];
	long colourBits;                   // +0xC
	char pad_0x10[0x34 - 0x10];
	unsigned char curveKind;           // +0x34
	char pad_0x35[0x36 - 0x35];
	short contourCount;                // +0x36
	short pointCount;                  // +0x38
	char pad_0x3a[0x3c - 0x3a];
	short *startPoints;                // +0x3C
	short *endPoints;                  // +0x40
	short *originalX;                  // +0x44
	short *originalY;                  // +0x48
	unsigned char *onCurve;            // +0x4C
	long *x;                           // +0x50
	long *y;                           // +0x54
	short *components;                 // +0x58
	char pad_0x5c[0x64 - 0x5c];
	void *instructions;                // +0x64
	long instructionSize;              // +0x68
	char pad_0x6c[0x74 - 0x6c];
	unsigned char gridFit;             // +0x74
	char pad_0x75[0x76 - 0x75];
	unsigned short index;              // +0x76
};
struct ScanConverter
{
	long left;                         // +0x0
	long right;                        // +0x4
	long bottom;                       // +0x8
	long top;                          // +0xC
	long top26;                        // +0x10
	long left26;                       // +0x14
	long rowBytes;                     // +0x18
	unsigned char *bitmap;             // +0x1C
	long ownsBitmap;                   // +0x20
	char pad_0x24[0x220c - 0x24];
	long rowDropoutUsed;               // +0x220C
	long columnDropoutUsed;            // +0x2210
};
struct tPoint { long x, y; };
struct tLine                   // line metrics, scaled
{
	long valid;
	tPoint ascent, descent, lineGap, advanceMax, caret;
};
struct tRawLine                // line metrics: font units, or pixels from the bitmap table
{
	long valid;
	short ascent, descent, lineGap, advanceMax;
	long caretX, caretY;
	short extra[2];                    // underline position and thickness
};
typedef void *(*T2KAllocProc)(void *ctx, unsigned long size);
struct T2K                     // the scaler
{
	unsigned long stamp1;              // +0x0
	tsiMemObject *mem;                 // +0x4
	long matrix[4];                    // +0x8
	tBitSet *bits;                     // +0x18
	long isIdentity;                   // +0x1C
	void *allocateContext;             // +0x20
	T2KAllocProc allocate;             // +0x24
	long useAllocate;                  // +0x28
	long f2c;                          // +0x2C
	long ownsBitmap;                   // +0x30
	long ownsSecondBitmap;             // +0x34
	char pad_0x38[0x40 - 0x38];
	void (*cb)(T2K *, long);           // +0x40
	long cbarg;                        // +0x44
	long expand;                       // +0x48
	long remap;                        // +0x4C
	void *f50;                         // +0x50
	void *f54;                         // +0x54
	char pad_0x58[0x64 - 0x58];
	tLine horizontal;                  // +0x64
	tPoint extra[2];                   // +0x90
	tLine vertical;                    // +0xA0
	long fcc;                          // +0xCC
	long advanceX;                     // +0xD0
	long advanceY;                     // +0xD4
	long linearAdvanceX;               // +0xD8
	long linearAdvanceY;               // +0xDC
	long top26;                        // +0xE0
	long left26;                       // +0xE4
	long fe8;                          // +0xE8
	long verticalAdvanceX;             // +0xEC
	long verticalAdvanceY;             // +0xF0
	long linearVerticalX;              // +0xF4
	long linearVerticalY;              // +0xF8
	long verticalTop26;                // +0xFC
	long verticalLeft26;               // +0x100
	Glyph *glyph;                      // +0x104
	unsigned short glyphIndex;         // +0x108
	char pad_0x10a[0x10c - 0x10a];
	long width;                        // +0x10C
	long height;                       // +0x110
	long rowBytes;                     // +0x114
	unsigned char *bitmap;             // +0x118
	void *secondBitmap;                // +0x11C
	long f120;                         // +0x120
	long xPpem;                        // +0x124
	long yPpem;                        // +0x128
	long xPpemFixed;                   // +0x12C
	long yPpemFixed;                   // +0x130
	long xLinearScale;                 // +0x134
	long yLinearScale;                 // +0x138
	AxisScale xScale;                  // +0x13C
	AxisScale yScale;                  // +0x150
	long flatness;                     // +0x164
	long hintedXPpem;                  // +0x168
	long hintedYPpem;                  // +0x16C
	unsigned char isHinted;            // +0x170
	char pad_0x171[0x174 - 0x171];
	long fontKind;                     // +0x174
	long useTable;                     // +0x178
	unsigned short unitsPerEm;         // +0x17C
	char pad_0x17e[0x180 - 0x17e];
	Font *font;                        // +0x180
	long f184;                         // +0x184
	unsigned long stamp2;              // +0x188
};
void tsi_Assert(tsiMemObject *t, int err);                     // 0x0089A578
void tsi_EmergencyShutDown(tsiMemObject *t);                   // 0x0089A632
void *tsi_AllocMem(tsiMemObject *t, unsigned long size);       // 0x0089A670
void tsi_DeAllocMem(tsiMemObject *t, void *p);
void tsi_DeleteMemhandler(tsiMemObject *t);
long FixMul16(long a, long b);                                 // 0x008A1C52
long FixDiv16(long a, long b);                                 // 0x008A1D6C
long Length(long x, long y);                                   // 0x008A1E46
unsigned short GetUnitsPerEm(Font *font);                      // 0x0089C1FF
long GetGlyphLimit(Font *font);                                // 0x0089C567
void GetLineMetrics(Font *font, tRawLine *horizontal, tRawLine *vertical);   // 0x0089C8DA
void GetTableMetrics(void *table, void *scaleTable, long xPpem, long yPpem, tRawLine *horizontal, tRawLine *vertical);   // 0x008A88F0
void MakeFixRec(long ppem, long unitsPerEm, AxisScale *fix);   // 0x0089AF4E
void ScaleX(T2K *t, short value, long *x, long *y);            // 0x0089DB4B
void ScaleY(T2K *t, short value, long *x, long *y);            // 0x0089DB9C
unsigned short sfnt_CharToGlyph(Font *t, unsigned short ch);
unsigned short sfnt_T1Func(Font *t, unsigned short x);
void *T1_8A0F13(void *t1, long a, long b);
void sfnt_C267(Font *f, long a, long b, void **p, void **q);
void SbitCache_8a8a8c(GlyphCache *cache, void *mem, long fbc, unsigned short glyphIndex, unsigned short size1, unsigned short size2, GlyphEntry *e);
void SbitRender_8a96bc(GlyphCache *cache, void *mem, GlyphEntry *e, long fbc, long f2c, unsigned char grey, int zero, int maxGrey);
void T2K_E2DA(T2K *t, long code, int level, char xFrac, char yFrac, unsigned char grey, unsigned short options);
inline long ScaleRounded(long ppem, long v, short upem) { return (ppem * v * 64 + (upem >> 1)) / upem; }
inline void ScaleInPlace(long *v, long ppem, short upem) { *v = (ppem * *v * 64 + (upem >> 1)) / upem; }
extern "C" {
void Done_8a2c7d(void *g);
Glyph *LoadGlyph_89c590(Font *f, long code, int hint, short *advance, short *verticalAdvance);
void Adv_89d610(Font *f, long code);
unsigned short CharToGlyph_89d5d9(Font *f, unsigned short ch);
void Hint_8a707c(void *h, long xp, long yp);    // 0x008A707C
void TTHint_8a7327(void *h, Glyph *g);
void T1Init_8a4036(void *h, long xp, long yp);
void T1Set_8a69f9(void *h, long blueValueCount, long blueFuzz, long blueScale, long blueShift, long *blueValues, long standardVW, long standardHW,
	long *stemSnapV, long *stemSnapH, long stemSnapVCount, long stemSnapHCount);
void T1Run_8a407d(void *h, long n, int k, Glyph *g);
void Merge_8a28f8(Glyph **acc, Glyph *g, unsigned short flags, long a, long b);
ScanConverter *Scan_8aa8f0(tsiMemObject *mem, unsigned short contourCount, short *startPoints, short *endPoints, long *x, long *y, unsigned char *onCurve, unsigned char grey,
	unsigned char curveKind, unsigned char rowDropout, unsigned char columnDropout, int dropoutA, int dropoutB, long flatness);
void Fin_8aab3e(ScanConverter *o, unsigned char isSmallHinted, unsigned char options, T2KAllocProc allocate, void *context, long expand, long remap, long widen);
void DelObj_8ab42b(ScanConverter *o);
}

#pragma code_seg(".text$0089D891")
static __declspec(noinline) tBitSet *NewBitSet(tsiMemObject *mem, long count)
{
	tBitSet *bits = (tBitSet *)tsi_AllocMem(mem, sizeof(tBitSet));
	bits->yPpem = -1;
	bits->xPpem = -1;
	bits->mem = mem;
	if (count > 0x800)
		count = 0x800;
	bits->size = ((count + 7) >> 3) * 2;
	bits->noRowDropout = (unsigned char *)tsi_AllocMem(mem, bits->size);
	bits->noColumnDropout = bits->noRowDropout + (bits->size >> 1);
	return bits;
}
#pragma code_seg(".text$0089D9D9")
static __declspec(noinline) void T2K_CheckPpem(T2K *t)
{
	if (t->hintedXPpem != t->xPpem || t->hintedYPpem != t->yPpem)
	{
		Font *font = t->font;
		if (font->hints)
		{
			t->isHinted = 0;
			Hint_8a707c(font->hints, t->xPpem, t->yPpem);
		}
		t->hintedXPpem = t->xPpem;
		t->hintedYPpem = t->yPpem;
	}
}
#pragma code_seg(".text$0089DA33")
static __declspec(noinline) void T2K_ScaleArr(short *src, long *dst, AxisScale *s, int n)
{
	short a = s->factor; long rnd = s->rounding; int i; int j;
	switch (s->mode) {
	case 0: {
		short sh = s->shift;
		for (j = 0; j < n; j++)
			dst[j] = (src[j] * a + rnd) >> sh;
		break; }
	case 1: {
		long den = s->divisor;
		for (i = 0; i < n; i++) {
			long q;
			long v = src[i] * a;
			if (v >= 0) q = (v + rnd) / den; else q = -((rnd - v) / den);
			dst[i] = q;
		}
		break; }
	case 2: {
		long fx = s->fixedScale;
		for (i = 0; i < n; i++)
			dst[i] = FixMul16(fx, src[i]);
		break; }
	}
}
#pragma code_seg(".text$0089DAEC")
static __declspec(noinline) void T2K_SetMatrix(T2K *t, int hint, long *matrix, long xPpem, long yPpem)
{
	t->matrix[0] = matrix[0];
	t->matrix[1] = matrix[1];
	t->matrix[2] = matrix[2];
	t->matrix[3] = matrix[3];
	t->isIdentity = (t->matrix[0] == 0x10000 && t->matrix[1] == 0 && t->matrix[2] == 0 && t->matrix[3] == 0x10000);
	t->xPpem = xPpem;
	t->yPpem = yPpem;
	if (hint)
		T2K_CheckPpem(t);
}
#pragma code_seg(".text$0089DBEB")
// Multiplies the caller's matrix with the font matrix of a Type 1 font.
static __declspec(noinline) void ApplyFontMatrix(Font *font, long *matrix)
{
	if (font->type1)
	{
		matrix[0] = FixMul16(matrix[2], font->type1->m01) + FixMul16(matrix[0], font->type1->m00);
		matrix[2] = FixMul16(matrix[2], font->type1->m11) + FixMul16(matrix[0], font->type1->m10);
		matrix[1] = FixMul16(matrix[3], font->type1->m01) + FixMul16(matrix[1], font->type1->m00);
		matrix[3] = FixMul16(matrix[3], font->type1->m11) + FixMul16(matrix[1], font->type1->m10);
	}
}
#pragma code_seg(".text$0089DC9A")
void NewTransformation(T2K *t, int hint, long xRes, long yRes, long *matrix, int useTable, int *error)
{
	tRawLine horizontal, vertical;
	long xLength, yLength, xScale, yScale, emSize, pixelSize;
	unsigned short unitsPerEm;
	int isRaw;

	*error = setjmp(t->mem->env);
	if (*error == 0)
	{
		if (!matrix)
			tsi_Assert(t->mem, 0x2711);
		if (xRes <= 0 || yRes <= 0)
			tsi_Assert(t->mem, 0x2712);
		ApplyFontMatrix(t->font, matrix);
		t->unitsPerEm = unitsPerEm = GetUnitsPerEm(t->font);
		if (matrix[2] != 0 && matrix[1] != 0)
		{
			xLength = Length(matrix[0], matrix[2]);
			yLength = Length(matrix[1], matrix[3]);
		}
		else
		{
			xLength = matrix[0];
			if (xLength < 0)
				xLength = -xLength;
			yLength = matrix[3];
			if (yLength < 0)
				yLength = -yLength;
		}
		xScale = FixMul16(xLength, (xRes << 16) / 72);
		yScale = FixMul16(yLength, (yRes << 16) / 72);
		t->xPpemFixed = xScale;
		t->yPpemFixed = yScale;
		emSize = unitsPerEm;
		t->xLinearScale = FixDiv16(t->xPpemFixed, emSize << 16);
		t->yLinearScale = FixDiv16(t->yPpemFixed, emSize << 16);
		xScale = (xScale + 0x8000) >> 16;
		yScale = (yScale + 0x8000) >> 16;
		if (xScale > 0 && yScale > 0)
		{
			matrix[0] = FixDiv16(matrix[0], xLength);
			matrix[2] = FixDiv16(matrix[2], xLength);
			matrix[3] = FixDiv16(matrix[3], yLength);
			matrix[1] = FixDiv16(matrix[1], yLength);
		}
		else
		{
			matrix[0] = 0;
			matrix[2] = 0;
			matrix[3] = 0;
			matrix[1] = 0;
		}
		if (t->font)
		{
			t->font->xPpem = xScale;
			t->font->yPpem = yScale;
		}
		T2K_SetMatrix(t, hint, matrix, xScale, yScale);
		MakeFixRec(xScale, emSize, &t->xScale);
		MakeFixRec(yScale, emSize, &t->yScale);
		if (!t->bits)
			t->bits = NewBitSet(t->mem, GetGlyphLimit(t->font));
		tBitSet *bits = t->bits;
		if (bits->xPpem != xScale || bits->yPpem != xScale)   // xScale for both, as in the binary
		{
			long size = bits->size;
			unsigned char *start = bits->noRowDropout;
			bits->xPpem = xScale;
			bits->yPpem = xScale;
			for (long i = 0; i < size; i++)
				start[i] = 0;
		}
		pixelSize = xScale;
		if (yScale < xScale)
			pixelSize = yScale;
		t->flatness = (pixelSize << 6) / (emSize * 2);
		t->horizontal.valid = 0;
		t->vertical.valid = 0;
		t->useTable = (useTable && t->font->bitmapTable && t->isIdentity);
		isRaw = 0;
		if (t->useTable)
		{
			Font *font = t->font;
			horizontal.extra[0] = font->underlinePosition;   // both, as in the binary
			horizontal.extra[1] = font->underlinePosition;
			vertical.extra[0] = 0;
			vertical.extra[1] = 0;
			GetTableMetrics(font->bitmapTable, font->bitmapScaleTable, xScale, yScale, &horizontal, &vertical);
			t->horizontal.valid = horizontal.valid;
			t->vertical.valid = vertical.valid;
		}
		if (!t->horizontal.valid && !t->vertical.valid)
		{
			GetLineMetrics(t->font, &horizontal, &vertical);
			isRaw = 1;
		}
		if (horizontal.valid)
		{
			t->horizontal.ascent.x = 0;
			t->horizontal.ascent.y = horizontal.ascent << 16;
			t->horizontal.descent.x = 0;
			t->horizontal.descent.y = horizontal.descent << 16;
			t->horizontal.lineGap.x = 0;
			t->horizontal.lineGap.y = horizontal.lineGap << 16;
			t->horizontal.advanceMax.x = (unsigned short)horizontal.advanceMax << 16;
			t->horizontal.advanceMax.y = 0;
			t->horizontal.caret.x = horizontal.caretX;
			t->horizontal.caret.y = horizontal.caretY;
			t->horizontal.valid = 1;
			if (isRaw)
			{
				if (!t->isIdentity)
				{
					long x = t->horizontal.caret.x;
					long y = t->horizontal.caret.y;
					t->horizontal.caret.x = FixMul16(t->matrix[0], x) + FixMul16(t->matrix[1], y);
					t->horizontal.caret.y = FixMul16(t->matrix[3], y) + FixMul16(t->matrix[2], x);
				}
				ScaleY(t, horizontal.ascent, &t->horizontal.ascent.x, &t->horizontal.ascent.y);
				ScaleY(t, horizontal.descent, &t->horizontal.descent.x, &t->horizontal.descent.y);
				ScaleY(t, horizontal.lineGap, &t->horizontal.lineGap.x, &t->horizontal.lineGap.y);
				ScaleX(t, horizontal.advanceMax, &t->horizontal.advanceMax.x, &t->horizontal.advanceMax.y);
				ScaleY(t, horizontal.extra[0], &t->extra[0].x, &t->extra[0].y);
				ScaleY(t, horizontal.extra[1], &t->extra[1].x, &t->extra[1].y);
			}
		}
		if (vertical.valid)
		{
			t->vertical.ascent.x = vertical.ascent << 16;
			t->vertical.ascent.y = 0;
			t->vertical.descent.x = vertical.descent << 16;
			t->vertical.descent.y = 0;
			t->vertical.lineGap.x = vertical.lineGap << 16;
			t->vertical.lineGap.y = 0;
			t->vertical.advanceMax.x = 0;
			t->vertical.advanceMax.y = (unsigned short)vertical.advanceMax << 16;
			t->vertical.caret.x = vertical.caretX;
			t->vertical.caret.y = vertical.caretY;
			t->vertical.valid = 1;
			if (isRaw)
			{
				if (!t->isIdentity)
				{
					long x = t->vertical.caret.x;
					long y = t->vertical.caret.y;
					t->vertical.caret.x = FixMul16(t->matrix[0], x) + FixMul16(t->matrix[1], y);
					t->vertical.caret.y = FixMul16(t->matrix[3], y) + FixMul16(t->matrix[2], x);
				}
				ScaleX(t, vertical.ascent, &t->vertical.ascent.x, &t->vertical.ascent.y);
				ScaleX(t, vertical.descent, &t->vertical.descent.x, &t->vertical.descent.y);
				ScaleX(t, vertical.lineGap, &t->vertical.lineGap.x, &t->vertical.lineGap.y);
				ScaleY(t, vertical.advanceMax, &t->vertical.advanceMax.x, &t->vertical.advanceMax.y);
			}
		}
	}
	else
		tsi_EmergencyShutDown(t->mem);
}
#pragma code_seg(".text$0089E1F5")
static void T2K_Release(int level, T2K *t)
{
	Done_8a2c7d(t->glyph);
	t->glyph = 0;
	if (level > 0) {
		if (t->bitmap != 0 && t->ownsBitmap != 0) {
			if (t->bitmap == t->mem->cache[5])
				t->mem->cacheInUse[5] = 1;
			else
				tsi_DeAllocMem(t->mem, t->bitmap);
			t->bitmap = 0;
			if (level > 99 && t->mem->cacheSize[5] > 0x100) {
				tsi_DeAllocMem(t->mem, t->mem->cache[5]);
				t->mem->cache[5] = 0;
				t->mem->cacheSize[5] = 0;
				t->mem->cacheInUse[5] = 1;
			}
		}
		if (t->secondBitmap != 0 && t->ownsSecondBitmap != 0) {
			tsi_DeAllocMem(t->mem, t->secondBitmap);
			t->secondBitmap = 0;
		}
	}
}
#pragma code_seg(".text$0089E29E")
void T2K_ReleaseSafe(T2K *t, int level, int *err)
{
	if ((*err = setjmp(t->mem->env)) == 0)
		T2K_Release(level, t);
	else
		tsi_EmergencyShutDown(t->mem);
}
#pragma code_seg(".text$0089E2DA")
void T2K_E2DA(T2K *t, long code, int level, char xFrac, char yFrac, unsigned char grey, unsigned short options)
{
	int dropoutA = 1, dropoutB = 0, isTrueType = 0, isType1 = 0;
	int hint = options & 0x80;
	long *x, *y;
	short advance, verticalAdvance;
	int n, n4;
	Glyph *g;
	unsigned short upem;
	int i;
	if (hint) {
		Font *font = t->font;
		FontHeader *head = font->head;
		if (head != 0 && (head->glyphDataFormat < 0x7d0 || head->glyphDataFormat > 0x7d2))
			isTrueType = 1;
		else
			isTrueType = 0;
		isType1 = font->type1 != 0;
		options &= 0xfffe;
		if (isTrueType) {
			if (t->xPpem < head->lowestRecPPEM || t->yPpem < head->lowestRecPPEM) {
				hint = 0;
				options &= 0xff7f;
				dropoutB = 1;
			}
		} else if (!isType1) {
			hint = 0;
			options &= 0xff7f;
		} else
			dropoutB = 1;
	}
	if (grey > 5) tsi_Assert(t->mem, 0x2713);
	upem = t->unitsPerEm;
	T2K_Release(1, t);
	t->font->xScale = t->xScale.fixedScale;
	t->font->yScale = t->yScale.fixedScale;
	if (options & 8) {
		g = LoadGlyph_89c590(t->font, code, hint, &advance, &verticalAdvance);
		Adv_89d610(t->font, code);
		if (level == 0) t->glyphIndex = (unsigned short)code;
	} else {
		g = LoadGlyph_89c590(t->font, CharToGlyph_89d5d9(t->font, code), hint, &advance, &verticalAdvance);
		if (level == 0) t->glyphIndex = g->index;
	}
	if (g == 0) tsi_Assert(t->mem, 0x2715);
	t->glyph = g;
	if (g->contourCount < 0) {
		long savedMatrix[4];
		void *savedInstructions;
		short *components;
		long savedInstructionSize;
		long savedXPixels, savedYPixels;
		Glyph *joined = 0;
		unsigned short flags;
		unsigned short allFlags = 0;
		unsigned short partOptions;
		int partLevel;
		components = g->components;
		savedInstructions = g->instructions;
		savedInstructionSize = g->instructionSize;
		g->components = 0;
		g->instructions = 0;
		g->instructionSize = 0;
		savedMatrix[0] = t->matrix[0]; savedMatrix[1] = t->matrix[1]; savedMatrix[2] = t->matrix[2]; savedMatrix[3] = t->matrix[3];
		savedXPixels = t->xPpem;
		savedYPixels = t->yPpem;
		partOptions = (unsigned char)((options & 0x9d) | 0xc);
		if (t->fontKind == 2) partOptions &= 0xfdfe;
		partLevel = level + 1;
		short *p = components;
		do {
			long partGlyph, offsetX, offsetY;
			long partMatrix[4];
			flags = (unsigned short)*p++;
			partGlyph = (unsigned short)*p++;
			allFlags |= flags;
			if (flags & 1) {
				offsetX = *p++;
				offsetY = *p++;
			} else {
				offsetX = *p++;
				if (flags & 2) {
					offsetY = (signed char)offsetX;
					offsetX = offsetX >> 8;
				} else {
					offsetY = offsetX & 0xff;
					offsetX = (offsetX >> 8) & 0xff;
				}
			}
			if (flags & 2) {
				ScaleInPlace(&offsetX, t->xPpem, t->unitsPerEm);
				ScaleInPlace(&offsetY, t->yPpem, t->unitsPerEm);
			}
			if (flags & 8) {
				partMatrix[0] = partMatrix[3] = (long)*p++ << 2;
				partMatrix[2] = partMatrix[1] = 0;
			} else if (flags & 0x40) {
				partMatrix[0] = (long)*p++ << 2;
				partMatrix[3] = (long)*p++ << 2;
				partMatrix[2] = partMatrix[1] = 0;
			} else if (flags & 0x80) {
				partMatrix[0] = (long)*p++ << 2;
				partMatrix[2] = (long)*p++ << 2;
				partMatrix[1] = (long)*p++ << 2;
				partMatrix[3] = (long)*p++ << 2;
			} else {
				partMatrix[0] = partMatrix[3] = 0x10000;
				partMatrix[2] = partMatrix[1] = 0;
			}
			T2K_SetMatrix(t, 0, partMatrix, t->xPpem, t->yPpem);
			T2K_E2DA(t, partGlyph, partLevel, xFrac, yFrac, 0, partOptions);
			T2K_SetMatrix(t, 0, savedMatrix, savedXPixels, savedYPixels);
			Merge_8a28f8(&joined, t->glyph, flags, offsetX, offsetY);
			if (joined != t->glyph)
				Done_8a2c7d(t->glyph);
			t->glyph = 0;
		} while (flags & 0x20);
		t->glyph = g = joined;
		if (g->instructions == t->mem->cache[3])
			t->mem->cacheInUse[3] = 1;
		else
			tsi_DeAllocMem(t->mem, g->instructions);
		g->instructions = savedInstructions;
		g->instructionSize = savedInstructionSize;
		tsi_DeAllocMem(t->mem, components);
		x = g->x;
		y = g->y;
		n = g->pointCount;
		n4 = n + 4;
		if (!(allFlags & 0x200)) {
			g->originalX[n] = 0;
			g->originalX[g->pointCount + 1] = g->originalX[t->glyph->pointCount] + advance;
			g->x[g->pointCount + 1] =
				ScaleRounded(t->xPpem, g->originalX[g->pointCount + 1], t->unitsPerEm);
			if (options & 0x81) {
				g->x[g->pointCount + 1] += 0x20;
				g->x[g->pointCount + 1] &= ~0x3f;
			}
			g->x[g->pointCount] = 0;
		}
		if (options & 0x80) {
			long sx = FixDiv16(upem, t->xPpem << 6);
			long sy = FixDiv16(upem, t->yPpem << 6);
			n = g->pointCount;
			n4 = n + 4;
			for (i = 0; i < n4; i++) {
				long xValue = x[i], yValue = y[i];
				long unitX = FixMul16(xValue, sx);
				yValue = FixMul16(yValue, sy);
				g->originalX[i] = unitX;
				g->originalY[i] = yValue;
			}
			if (hint && isTrueType)
				TTHint_8a7327(t->font->hints, g);
		}
	} else {
		n = g->pointCount;
		n4 = n + 4;
		x = g->x;
		y = g->y;
		if (hint && !(options & 0x10) && n > 0) {
			if (isTrueType) {
				T2K_ScaleArr(g->originalX, x, &t->xScale, n4);
				T2K_ScaleArr(g->originalY, y, &t->yScale, n4);
				TTHint_8a7327(t->font->hints, g);
			}
			if (isType1) {
				T1Init_8a4036(t->font->type1Hints, t->xPpem, t->yPpem);
				T1Set_8a69f9(t->font->type1Hints, t->font->type1->blueValueCount, t->font->type1->blueFuzz, t->font->type1->blueScale, t->font->type1->blueShift,
					t->font->type1->blueValues, t->font->type1->standardVW, t->font->type1->standardHW, t->font->type1->stemSnapV, t->font->type1->stemSnapH,
					t->font->type1->stemSnapVCount, t->font->type1->stemSnapHCount);
				T1Run_8a407d(t->font->type1Hints, n, 4, g);
			}
		} else {
			T2K_ScaleArr(g->originalX, x, &t->xScale, n4);
			T2K_ScaleArr(g->originalY, y, &t->yScale, n4);
			if (options & 0x10) {
				if (xFrac) {
					for (i = 0; i < n; i++) x[i] += xFrac;
				}
				if (yFrac) {
					for (i = 0; i < n; i++) y[i] -= yFrac;
				}
			}
		}
	}
	t->linearAdvanceX = (unsigned long)(unsigned short)advance << 16;
	t->linearAdvanceY = 0;
	t->linearVerticalY = (unsigned long)(unsigned short)verticalAdvance << 16;
	t->linearVerticalX = 0;
	if (level == 0) {
		int centre;
		long origin;
		if ((options & 0x140) && !hint) centre = 1; else centre = 0;
		origin = x[n];
		if (origin != 0) {
			for (i = 0; i < n4; i++) x[i] -= origin;
		}
		origin = y[n];
		if (origin != 0) {
			for (i = 0; i < n4; i++) y[i] -= origin;
		}
		if (!(options & 0x10)) {
			long x0 = x[n], x1 = x[n + 1];
			long nx0 = (x0 + 0x20) & ~0x3f;
			long nx1 = ((x1 - x0 + 0x20) & ~0x3f) + nx0;
			x[n] = nx0;
			x[n + 1] = nx1;
			if (centre && n > 0) {
				long shift = (nx1 - x1 - x0 + nx0) >> 1;
				if (shift) {
					for (i = 0; i < n; i++) x[i] += shift;
				}
			}
		}
	}
	t->linearAdvanceX = FixMul16(t->linearAdvanceX, t->xLinearScale);
	t->linearVerticalY = FixMul16(t->linearVerticalY, t->yLinearScale);
	x[n] <<= 10;
	y[n] <<= 10;
	x[n + 1] <<= 10;
	y[n + 1] <<= 10;
	x[n + 2] <<= 10;
	y[n + 2] <<= 10;
	x[n + 3] <<= 10;
	y[n + 3] <<= 10;
	if (t->isIdentity == 0) {
		long xValue, yValue;
		long m00 = t->matrix[0], m01 = t->matrix[1], m10 = t->matrix[2], m11 = t->matrix[3];
		if (m01 == 0 && m10 == 0) {
			for (i = 0; i < n4; i++) {
				xValue = x[i]; yValue = y[i];
				x[i] = FixMul16(m00, xValue);
				y[i] = FixMul16(m11, yValue);
			}
		} else {
			for (i = 0; i < n4; i++) {
				xValue = x[i]; yValue = y[i];
				x[i] = FixMul16(m01, yValue) + FixMul16(m00, xValue);
				y[i] = FixMul16(m11, yValue) + FixMul16(m10, xValue);
			}
		}
		xValue = t->linearAdvanceX;
		t->linearAdvanceX = FixMul16(m00, xValue);
		t->linearAdvanceY = FixMul16(m10, xValue);
		yValue = t->linearVerticalY;
		t->linearVerticalX = FixMul16(m01, yValue);
		t->linearVerticalY = FixMul16(m11, yValue);
	}
	t->advanceX = x[n + 1] - x[n];
	t->advanceY = y[n + 1] - y[n];
	t->verticalAdvanceX = x[n + 2] - x[n + 3];
	t->verticalAdvanceY = y[n + 2] - y[n + 3];
	x[n] >>= 10;
	y[n] >>= 10;
	x[n + 1] >>= 10;
	y[n + 1] >>= 10;
	x[n + 2] >>= 10;
	y[n + 2] >>= 10;
	x[n + 3] >>= 10;
	y[n + 3] >>= 10;
	t->secondBitmap = 0;
	t->bitmap = 0;
	t->rowBytes = 0;
	t->width = 0;
	t->height = 0;
	t->top26 = 0;
	t->left26 = 0;
	t->verticalTop26 = 0;
	t->verticalLeft26 = 0;
	g->gridFit = 1;
	{
		long limit = 0xff;
		if (hint && isTrueType) {
			if (t->isIdentity != 0) {
				unsigned long ppemFlags = t->font->hints->flags;
				if ((ppemFlags & 0xff) != 0xff) limit = ppemFlags & 0xff;
				if (ppemFlags & 0x2000) limit = 0;
			}
			unsigned long hintFlags = t->font->hints->flags;
			dropoutA = (hintFlags >> 17) & 1;
			dropoutB = (hintFlags >> 18) & 1;
			unsigned char fit;
			if (hintFlags & 0x10000) fit = 1; else fit = 0;
			g->gridFit = fit;
		}
		if (t->xPpem > limit) g->gridFit = 0;
	}
	if ((options & 2) && g->pointCount > 0) {
		unsigned char isSmallHinted, rowDropout, columnDropout;
		ScanConverter *o = 0;
		unsigned short index;
		if (t->isHinted && (options & 1) && t->hintedXPpem <= 0x18) isSmallHinted = 1; else isSmallHinted = 0;
		if (g->colourBits <= 0) {
			rowDropout = columnDropout = g->gridFit;
			index = t->glyphIndex;
			if (grey == 0 && t->isIdentity != 0 && rowDropout != 0 && index < 0x800) {
				if (t->bits->noRowDropout[index >> 3] & (1 << (index & 7))) rowDropout = 0;
				if (t->bits->noColumnDropout[index >> 3] & (1 << (index & 7))) columnDropout = 0;
			}
			int widen = 0;
			if (options & 0x100) widen = 1;
			o = Scan_8aa8f0(t->mem, g->contourCount, g->startPoints, g->endPoints, x, y,
				g->onCurve, grey, g->curveKind, rowDropout, columnDropout, dropoutA, dropoutB, t->flatness);
			if (t->useAllocate)
				Fin_8aab3e(o, isSmallHinted, (unsigned char)options & ~0xdf, t->allocate, t->allocateContext, t->expand, t->remap, widen);
			else
				Fin_8aab3e(o, isSmallHinted, (unsigned char)options & ~0xdf, 0, 0, t->expand, t->remap, widen);
			t->ownsBitmap = o->ownsBitmap;
			t->width = o->right - o->left;
			t->height = o->top - o->bottom;
			t->top26 = o->top26;
			t->left26 = o->left26;
			t->verticalTop26 = o->top26;
			t->verticalLeft26 = o->left26;
			t->rowBytes = o->rowBytes;
			if (grey == 0 && t->isIdentity != 0 && !(options & 0x20)) {
				if (o->rowDropoutUsed == 0 && index < 0x800)
					t->bits->noRowDropout[index >> 3] |= 1 << (index & 7);
				if (o->columnDropoutUsed == 0 && index < 0x800)
					t->bits->noColumnDropout[index >> 3] |= 1 << (index & 7);
			}
		}
		t->verticalLeft26 -= x[n + 2];
		t->verticalTop26 -= y[n + 2];
		if (g->colourBits <= 0) {
			t->bitmap = o->bitmap;
			o->bitmap = 0;
			t->secondBitmap = 0;
		}
		if (x[n] != 0) t->left26 -= x[n];
		if (y[n] != 0) t->top26 -= y[n];
		t->left26 &= ~0x3f;
		t->top26 &= ~0x3f;
		DelObj_8ab42b(o);
	}
	if (!(options & 4)) {
		Done_8a2c7d(t->glyph);
		t->glyph = 0;
	}
}
#pragma code_seg(".text$0089EFD1")
// fetches the embedded bitmap of a glyph from the cache; false if the font has none
static __declspec(noinline) int T2K_EFD1(unsigned short code, unsigned char grey, unsigned long cmd, T2K *t)
{
	int result = 0;
	GlyphCache *cache = t->font->bitmapTable;
	void *cacheMem = t->font->bitmapScaleTable;
	if (t->isIdentity != 0 && cache != 0 && t->font->f2c != 0) {
		GlyphEntry *e = &cache->entry;
		unsigned short size1 = (unsigned short)t->xPpem;
		unsigned short size2 = (unsigned short)t->yPpem;
		unsigned short glyphIndex;
		if (cmd & 8)
			glyphIndex = code;
		else
			glyphIndex = CharToGlyph_89d5d9(t->font, code);
		if (e->glyphIndex == glyphIndex && size1 == e->size1 && size2 == e->size2 && e->bits != 0)
			result = 1;
		else {
			SbitCache_8a8a8c(cache, cacheMem, t->font->fbc, glyphIndex, size1, size2, e);
			result = e->glyphIndex == glyphIndex && size1 == e->size1 && size2 == e->size2 && e->bits != 0;
		}
		if (result) {
			SbitRender_8a96bc(cache, cacheMem, e, t->font->fbc, t->font->f2c, grey, 0, t->expand != 0 ? 0xff : 0x7e);
			t->bitmap = e->baseAddr;
			e->baseAddr = 0;
			t->ownsBitmap = 1;
			t->glyphIndex = glyphIndex;
			if (t->useAllocate != 0) {
				unsigned char *p = (unsigned char *)t->allocate(t->allocateContext, e->size);
				if (p != 0) {
					unsigned long n = e->size;
					for (unsigned long i = 0; i < n; i++)
						p[i] = t->bitmap[i];
					tsi_DeAllocMem(t->mem, t->bitmap);
					t->bitmap = p;
					t->ownsBitmap = 0;
				}
			}
			if (t->bitmap != 0) {
				t->advanceX = e->f1e;
				t->advanceY = 0;
				t->rowBytes = (long)e->f2c;
				e->f2c = 0;
				t->width = e->f18;
				t->height = e->f16;
				t->fcc = 1;
				t->left26 = e->f1a << 6;
				t->top26 = e->f1c << 6;
				t->linearAdvanceX = t->advanceX = e->f1e << 16;
				t->linearAdvanceY = 0;
				t->advanceY = 0;
				t->fe8 = 1;
				t->verticalLeft26 = e->f20 << 6;
				t->verticalTop26 = e->f22 << 6;
				t->linearVerticalY = t->verticalAdvanceY = e->f24 << 16;
				t->linearVerticalX = 0;
				t->verticalAdvanceX = 0;
				if (e->f28 != 0) {
					if ((e->flags & 1) == 0)
						t->fcc = 0;
					if ((e->flags & 2) == 0)
						t->fe8 = 0;
				}
			} else
				result = 0;
		}
	}
	return result;
}
#pragma code_seg(".text$0089F23B")
void T2K_RenderGlyph(T2K *t, long code, char xFrac, char yFrac, unsigned char grey, unsigned long cmd, int *errCode)
{
	unsigned long ucmd = cmd;
	*errCode = setjmp(t->mem->env);
	if (*errCode == 0) {
		int one;
		if (t->mem->stamp2 != 0xAA005501) tsi_Assert(t->mem, 0x2723);
		t->font->fb0 = ucmd & 0x80;
		t->font->fb8 = grey;
		ucmd &= 0xFFFE;
		one = 1;
		t->useAllocate = (t->allocate != 0 && t->cb == 0 && (ucmd & 0x100) == 0) ? one : 0;
		t->f2c = ~(ucmd >> 8) & one;
		if (t->useTable != 0 && (ucmd & 2) != 0) {
			if (T2K_EFD1(code, grey, ucmd, t) != 0) {
				t->f120 = one;
				goto done;
			}
		}
		t->f120 = 0;
		T2K_E2DA(t, code, 0, xFrac, yFrac, grey, ucmd);
		t->fe8 = 0;
		t->fcc = one;
	done:
		if (t->cb != 0)
			t->cb(t, t->cbarg);
	} else {
		tsi_EmergencyShutDown(t->mem);
	}
}
#pragma code_seg(".text$0089F353")
void T2K_NewTransformation(T2K *t, long a, long b, int *errCode)
{
	Font *font = t->font;
	*errCode = setjmp(t->mem->env);
	if (*errCode == 0) {
		tsi_DeAllocMem(t->mem, t->f50);
		t->f50 = 0;
		tsi_DeAllocMem(t->mem, t->f54);
		t->f54 = 0;
		if (font->type1 != 0)
			t->f50 = T1_8A0F13(font->type1, a, b);
		else
			sfnt_C267(font, a, b, &t->f50, &t->f54);
	} else {
		tsi_EmergencyShutDown(t->mem);
	}
}
#pragma code_seg(".text$0089F3E6")
void T2K_DeleteT2K(T2K *t, int *errCode)
{
	*errCode = setjmp(t->mem->env);
	if (*errCode == 0) {
		tBitSet *x;
		if (t->stamp1 != 0x5A1234A5 || t->stamp2 != 0xA5FEDC5A)
			tsi_Assert(t->mem, 0x2717);
		T2K_Release(2, t);
		tsi_DeAllocMem(t->mem, t->font->f8c);
		t->font->f8c = 0;
		tsi_DeAllocMem(t->mem, t->f50);
		tsi_DeAllocMem(t->mem, t->f54);
		x = t->bits;
		if (x != 0) {
			tsi_DeAllocMem(x->mem, x->noRowDropout);
			tsi_DeAllocMem(x->mem, x);
		}
		tsi_DeleteMemhandler(t->mem);
		tsi_DeAllocMem(t->mem, t);
	} else {
		tsi_EmergencyShutDown(t->mem);
	}
}
#pragma code_seg(".text$0089F4B2")
unsigned short T2K_GetGlyphIndex(T2K *t, unsigned short ch, int *errCode)
{
	*errCode = setjmp(t->mem->env);
	if (*errCode == 0)
		return sfnt_CharToGlyph(t->font, ch);
	tsi_EmergencyShutDown(t->mem);
	return 0;
}
#pragma code_seg(".text$0089F4F3")
long T2K_GetT1Value(T2K *t, unsigned short x, int *errCode)
{
	long r;
	*errCode = setjmp(t->mem->env);
	if (*errCode == 0)
		r = sfnt_T1Func(t->font, x);
	else
		tsi_EmergencyShutDown(t->mem);
	return r;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
