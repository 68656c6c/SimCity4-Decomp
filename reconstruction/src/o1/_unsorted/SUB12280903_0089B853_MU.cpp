// flags: o1
// Origin: Type Solutions T2K font scaler (names inferred).
// T2K font scaler: sfnt_ReadGlyph (0089C590) and its file-static glyph reader (0089B853,
// stream in eax, memory object in ecx: it only gets that convention next to its caller).
#include <setjmp.h>
#include <string.h>
typedef unsigned long uint32_0089B853;
struct tsiMemObject_0089B853 {
	uint32_0089B853 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32_0089B853 stamp2; uint32_0089B853 stamp3;
};
typedef int (*ReadDataProc)(void *id, unsigned char *dst, unsigned long pos, unsigned long n);
struct InputStream_0089B853 {
	unsigned char *privateBase;     // +0
	ReadDataProc ReadToRamFunc;     // +4
	void *nonRamID;                 // +8
	unsigned char byteBuf;          // +0xC
	unsigned char cache[512];       // +0xD
	unsigned char pad20D[3];
	unsigned long cacheRemaining;   // +0x210
	unsigned long cacheCount;       // +0x214
	unsigned long cachePos;         // +0x218
	unsigned long pos;              // +0x21C
	unsigned long maxPos;           // +0x220
	unsigned long baseAddr;         // +0x224
	unsigned char flag;             // +0x228
	tsiMemObject_0089B853 *mem;              // +0x22C
	unsigned long f230, f234;
	unsigned char f238;
};
void tsi_Assert_0089B853(tsiMemObject_0089B853 *t, int err);
void *tsi_AllocMem_0089B853(tsiMemObject_0089B853 *t, size_t size);
int PRIVATE_Refill_0089B853(InputStream_0089B853 *in);
long ReadInt32_0089B853(InputStream_0089B853 *in);
short ReadInt16_0089B853(InputStream_0089B853 *in);
long Tell_InputStream_0089B853(InputStream_0089B853 *in);
void Seek_InputStream_0089B853(InputStream_0089B853 *in, long offset);

__forceinline int RUB_0089B853(InputStream_0089B853 *in)
{
	int v;
	if (in->privateBase) {
		if (in->ReadToRamFunc) {
			if (in->pos - in->cachePos + 1 > in->cacheCount) PRIVATE_Refill_0089B853(in);
			v = in->privateBase[in->pos++ - in->cachePos];
		} else
			v = in->privateBase[in->pos++];
	} else {
		if (in->ReadToRamFunc(in->nonRamID, &in->byteBuf, in->pos++, 1) < 0) { tsi_Assert_0089B853(in->mem, 0x2728); v = 0; }
		else v = in->byteBuf;
	}
	return v;
}
InputStream_0089B853 *New_InputStream3a_0089B853(tsiMemObject_0089B853 *mem, InputStream_0089B853 *src, long offset, long size, int zero, int *errCode);   // 0x0089ABAD
void Delete_InputStream_0089B853(InputStream_0089B853 *in, int *errCode);   // 0x0089AE0C
struct DirEntry_0089B853 { tsiMemObject_0089B853 *mem; long tag; long checkSum; long offset; long length; };
struct GlyphClass_0089B853 {
	tsiMemObject_0089B853 *mem;      // +0
	short contourCount4;    // +4
	int pointCount8;        // +8
	int f0c, f10;
	short sp0[8], ep0[8];   // +0x14 inline start/end point storage (small glyphs)
	short f34, numContours; // +0x34, +0x36
	short numPoints;        // +0x38
	short *sp, *ep;         // +0x3c, +0x40
	short *x, *y;           // +0x44, +0x48
	unsigned char *onCurve; // +0x4c
	int f50, f54;
	unsigned short *compData; // +0x58
	int compLen;            // +0x5c
	int compCap;            // +0x60
	unsigned char *hints;   // +0x64
	int hintLen;            // +0x68
	short xmin, ymin, xmax, ymax; // +0x6c..+0x72
	short f74;
	unsigned short index;   // +0x76
};
typedef unsigned char uint8_0089B853;
void *tsi_ReAllocMem_0089B853(tsiMemObject_0089B853 *t, void *p, long size);                   // 0x89A714
void *tsi_AllocCache_0089B853(tsiMemObject_0089B853 *t, unsigned long size, int which);        // 0x89A822
void ReadSegment_0089B853(InputStream_0089B853 *in, void *dst, long n);                        // 0x89AA77
void GlyphAllocPoints_0089B853(GlyphClass_0089B853 *g, int n);                                 // 0x8A2C3A
struct LocaT_0089B853 { tsiMemObject_0089B853 *mem; unsigned long *offsets; long n; };
struct MetricT_0089B853 { tsiMemObject_0089B853 *mem; long a, b; short *lsb; unsigned short *adv; };   // +0xC / +0x10 arrays
struct HheaT_0089B853 { char pad[8]; short ascender; short descender; short lineGap; };   // +8, +0xA, +0xC
struct HeadT_0089B853 { char pad[0x38]; short glyphDataFormat; };
struct sfntClass_0089B853;
DirEntry_0089B853 *FindTable_0089B853(sfntClass_0089B853 *t, long tag);   // 0x0089C233
struct sfntClass_0089B853 {
	void *dir;                      // +0
	char pad04[0x1c];
	void *t1;                       // +0x20
	char pad24[0x10];
	void *t1work;                   // +0x34
	char pad38[4];
	HeadT_0089B853 *head;                    // +0x3C
	char pad40[4];
	LocaT_0089B853 *loca;                    // +0x44
	char pad48[4];
	HheaT_0089B853 *hhea;                    // +0x4C
	char pad50[4];
	MetricT_0089B853 *hmtx;                  // +0x54
	MetricT_0089B853 *vmtx;                  // +0x58
	char pad5c[0x84 - 0x5c];
	long limitA;                    // +0x84
	long limitB;                    // +0x88
	char pad8c[0xbc - 0x8c];
	InputStream_0089B853 *in;                // +0xBC
	char padc0[8];
	tsiMemObject_0089B853 *mem;              // +0xC8
	long fcc;                       // +0xCC
	long numGlyphs;                 // +0xD0
};
GlyphClass_0089B853 *T1_GetGlyph_0089B853(void *t1, long idx, unsigned short *a, unsigned short *b, void *work, long limit);   // 0x008A0B02
void T1_Release_0089B853(void *work);   // 0x008A46EE
GlyphClass_0089B853 *NewEmptyGlyph_0089B853(tsiMemObject_0089B853 *mem, short lsb, short adv, short vadv, unsigned short vtop);   // 0x008A2E14
GlyphClass_0089B853 *NewCompoundGlyph_0089B853(tsiMemObject_0089B853 *mem, InputStream_0089B853 *in, char flag, short lsb, short adv, short vadv, unsigned short vtop, long fcc);   // 0x008A2EBE

__forceinline unsigned char ReadUByte_0089B853(InputStream_0089B853 *in)
{
	unsigned char v;
	if (in->privateBase) {
		if (in->ReadToRamFunc) {
			if (in->pos - in->cachePos + 1 > in->cacheCount) PRIVATE_Refill_0089B853(in);
			v = in->privateBase[in->pos++ - in->cachePos];
		} else
			v = in->privateBase[in->pos++];
	} else {
		if (in->ReadToRamFunc(in->nonRamID, &in->byteBuf, in->pos++, 1) < 0) { tsi_Assert_0089B853(in->mem, 0x2728); v = 0; }
		else v = in->byteBuf;
	}
	return v;
}

#pragma code_seg(".text$0089B853")
static __declspec(noinline) GlyphClass_0089B853 *NewSimpleGlyph_0089B853(tsiMemObject_0089B853 *mem, InputStream_0089B853 *in, char readHints, short lsb, short advanceWidth, short topBearing, short advanceHeight)
{
    int contourCount, pointCount, i, count, hasInstructions;
    unsigned char *pointFlags;
    short flags, *xs, x, *ys;
    unsigned short *components;
    GlyphClass_0089B853 *glyph = (GlyphClass_0089B853 *)tsi_AllocCache_0089B853(mem, 0x78, 0);
    glyph->mem = mem;
    glyph->ep = 0;
    glyph->sp = 0;
    glyph->compData = 0;
    glyph->f54 = 0;
    glyph->f50 = 0;
    contourCount = ReadInt16_0089B853(in);
    glyph->numContours = contourCount;
    glyph->xmin = ReadInt16_0089B853(in);
    glyph->ymin = ReadInt16_0089B853(in);
    glyph->xmax = ReadInt16_0089B853(in);
    glyph->ymax = ReadInt16_0089B853(in);
    pointCount = 0;
    glyph->compLen = 0;
    glyph->hintLen = 0;
    glyph->hints = 0;
    glyph->f0c = 0;
    glyph->f10 = 0;
    glyph->f34 = 2;
    glyph->contourCount4 = 0;
    glyph->pointCount8 = 0;
    if (contourCount < 0)
    {
        count = 0;
        glyph->compCap = 0x400;
        components = (unsigned short *)tsi_AllocMem_0089B853(glyph->mem, glyph->compCap * 2);
        do
        {
            if (count >= glyph->compCap - 10)
            {
                glyph->compCap = glyph->compCap / 2 + glyph->compCap;
                components = (unsigned short *)tsi_ReAllocMem_0089B853(glyph->mem, components, glyph->compCap * 2);
            }
            flags = ReadInt16_0089B853(in);
            hasInstructions = (flags & 0x100) != 0;
            components[count++] = flags;
            components[count++] = ReadInt16_0089B853(in);
            if (flags & 1)
            {
                components[count++] = ReadInt16_0089B853(in);
                components[count++] = ReadInt16_0089B853(in);
            }
            else
            {
                components[count++] = ReadInt16_0089B853(in);
            }
            if (flags & 8)
            {
                components[count++] = ReadInt16_0089B853(in);
            }
            else
            {
                if (flags & 0x40)
                {
                    components[count++] = ReadInt16_0089B853(in);
                    components[count++] = ReadInt16_0089B853(in);
                }
                else
                {
                    if (flags & 0x80)
                    {
                        components[count++] = ReadInt16_0089B853(in);
                        components[count++] = ReadInt16_0089B853(in);
                        components[count++] = ReadInt16_0089B853(in);
                        components[count++] = ReadInt16_0089B853(in);
                    }
                }
            }
        }
        while (flags & 0x20);
        glyph->hintLen = 0;
        if (hasInstructions)
        {
            glyph->hintLen = ReadInt16_0089B853(in);
            if (readHints)
            {
                if (glyph->hintLen > 0)
                {
                    glyph->hints = (unsigned char *)tsi_AllocCache_0089B853(glyph->mem, glyph->hintLen, 3);
                    ReadSegment_0089B853(in, glyph->hints, glyph->hintLen);
                }
            }
            else
            {
                in->pos += glyph->hintLen;
                glyph->hintLen = 0;
            }
        }
        GlyphAllocPoints_0089B853(glyph, 0);
        xs = glyph->x;
        ys = glyph->y;
        glyph->compLen = count;
        glyph->compData = components;
    }
    else
    {
        if (contourCount > 0)
        {
            x = 0;
            if (contourCount <= 8)
            {
                glyph->sp = glyph->sp0;
                glyph->ep = glyph->sp + 8;
            }
            else
            {
                glyph->sp = (short *)tsi_AllocMem_0089B853(glyph->mem, contourCount * 4);
                glyph->ep = glyph->sp + contourCount;
            }
            for (i = 0; i < contourCount; i++)
            {
                glyph->sp[i] = x;
                x = ReadInt16_0089B853(in);
                glyph->ep[i] = x;
                x++;
            }
            pointCount = x;
            glyph->hintLen = ReadInt16_0089B853(in);
            if (readHints)
            {
                if (glyph->hintLen > 0)
                {
                    glyph->hints = (unsigned char *)tsi_AllocCache_0089B853(glyph->mem, glyph->hintLen, 3);
                    ReadSegment_0089B853(in, glyph->hints, glyph->hintLen);
                }
            }
            else
            {
                in->pos += glyph->hintLen;
                glyph->hintLen = 0;
            }
            GlyphAllocPoints_0089B853(glyph, pointCount);
            xs = glyph->x;
            ys = glyph->y;
            pointFlags = glyph->onCurve;
            i = 0;
            glyph->contourCount4 = contourCount;
            glyph->pointCount8 = (short)pointCount;
            while (i < pointCount)
            {
                uint8_0089B853 f = ReadUByte_0089B853(in);
                pointFlags[i++] = f;
                if (f & 8)
                {
                    int rep = (uint8_0089B853)RUB_0089B853(in);
                    while (rep-- > 0)
                    {
                        if (i >= pointCount)
                        {
                            break;
                        }
                        pointFlags[i++] = f;
                    }
                }
            }
            x = 0;
            for (i = 0; i < pointCount; i++)
            {
                uint8_0089B853 f = pointFlags[i];
                if (f & 2)
                {
                    if (f & 0x10)
                    {
                        x += (uint8_0089B853)RUB_0089B853(in);
                    }
                    else
                    {
                        x -= (uint8_0089B853)RUB_0089B853(in);
                    }
                }
                else
                {
                    if (!(f & 0x10))
                    {
                        unsigned short value = (unsigned short)(RUB_0089B853(in) << 8);
                        x += value | (uint8_0089B853)RUB_0089B853(in);
                    }
                }
                xs[i] = x;
            }
            x = 0;
            i = 0;
            while (i < pointCount)
            {
                uint8_0089B853 f = pointFlags[i];
                pointFlags[i] = f & 1;
                if (f & 4)
                {
                    if (f & 0x20)
                    {
                        x += (uint8_0089B853)RUB_0089B853(in);
                    }
                    else
                    {
                        x -= (uint8_0089B853)RUB_0089B853(in);
                    }
                }
                else
                {
                    if (!(f & 0x20))
                    {
                        unsigned short value = (unsigned short)(RUB_0089B853(in) << 8);
                        x += value | (uint8_0089B853)RUB_0089B853(in);
                    }
                }
                ys[i] = x;
                i++;
            }
        }
        else
        {
            glyph->numPoints = 0;
            return glyph;
        }
    }
    ys[pointCount] = 0;
    xs[pointCount] = glyph->xmin - lsb;
    ys[pointCount + 1] = 0;
    xs[pointCount + 1] = xs[pointCount] + advanceWidth;
    short middle = (xs[pointCount] + xs[pointCount + 1]) >> 1;
    ys[pointCount + 2] = glyph->ymax + topBearing;
    xs[pointCount + 2] = middle;
    ys[pointCount + 3] = ys[pointCount + 2] - advanceHeight;
    xs[pointCount + 3] = middle;
    glyph->numPoints = pointCount;
    return glyph;
}
#pragma code_seg(".text$0089C590")
GlyphClass_0089B853 *sfnt_ReadGlyph_0089B853(sfntClass_0089B853 *t, long glyphIndex, char flag, unsigned short *outA, unsigned short *outB)
{
	GlyphClass_0089B853 *g;
	long limit;
	*outA = 0;
	*outB = 0;
	limit = 0;
	if (t->t1) {
		if (t->limitA != -1 && t->limitB != -1)
			limit = t->limitA < t->limitB ? t->limitA : t->limitB;
		if (flag) {
			g = T1_GetGlyph_0089B853(t->t1, glyphIndex, outA, outB, t->t1work, limit);
			if (*(short *)((char *)g + 0x38) == 0)
				T1_Release_0089B853(t->t1work);
		} else {
			g = T1_GetGlyph_0089B853(t->t1, glyphIndex, outA, outB, 0, -1);
		}
	} else {
		DirEntry_0089B853 *glyf = FindTable_0089B853(t, 0x676C7966);
		if (glyf && t->loca && (t->hmtx || t->vmtx) && glyphIndex >= 0 && glyphIndex < t->numGlyphs) {
			unsigned long start = t->loca->offsets[glyphIndex];
			unsigned long end = t->loca->offsets[glyphIndex + 1];
			long size = end - start;
			short lsb, adv, vadv;
			unsigned short vtop;
			if (t->hmtx) {
				adv = t->hmtx->adv[glyphIndex];
				lsb = t->hmtx->lsb[glyphIndex];
			} else {
				adv = 0x800;
				lsb = 0;
			}
			vtop = 0;
			vadv = 0;
			if (t->vmtx) {
				vtop = t->vmtx->adv[glyphIndex];
				vadv = t->vmtx->lsb[glyphIndex];
			} else if (t->hhea) {
				vtop = t->hhea->lineGap - t->hhea->descender + t->hhea->ascender;
				vadv = vtop / 10;
			}
			if (end > start) {
				InputStream_0089B853 *in = New_InputStream3a_0089B853(t->mem, t->in, glyf->offset + start, size, 2, 0);
				short fmt = t->head->glyphDataFormat;
				if (fmt == 2000) {
					g = NewCompoundGlyph_0089B853(t->mem, in, flag, lsb, adv, vadv, vtop, t->fcc);
				} else {
					if (fmt != 0)
						tsi_Assert_0089B853(t->mem, 0x2729);
					g = NewSimpleGlyph_0089B853(t->mem, in, flag, lsb, adv, vadv, vtop);
				}
				Delete_InputStream_0089B853(in, 0);
			} else {
				g = NewEmptyGlyph_0089B853(t->mem, lsb, adv, vadv, vtop);
			}
			*outA = adv;
			*outB = vtop;
		} else {
			g = NewEmptyGlyph_0089B853(t->mem, 0, 0, 0, 0);
		}
	}
	g->index = (unsigned short)glyphIndex;
	return g;
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
