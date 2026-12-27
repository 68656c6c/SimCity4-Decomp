// flags: o1
// Origin: Type Solutions T2K font scaler, t2ksfnt.c cmap lookup (names inferred from the public T2K source).
// File-static in the original, with the cmap in a register and the character code on the stack.
struct tsiMemObject_0089AFD4;
struct CmapRec_0089AFD4 { unsigned short platformID, specificID; long offset; };
struct cmapClass_0089AFD4 {
	tsiMemObject_0089AFD4 *mem;          // +0
	short version;              // +4
	short numTables;            // +6
	long numGlyphs;             // +8
	CmapRec_0089AFD4 **recs;             // +0xC
	unsigned char *data;        // +0x10
	long size;                  // +0x14
	short chosen;               // +0x18
	unsigned short format;      // +0x1A
};
#define BE16(p) ((unsigned short)(((p)[0] << 8) | (p)[1]))
#define RD16(p) (hi8 = *p++, (unsigned short)((hi8 << 8) | *p++))

// cmap format 4 (segment mapping to delta values)
#pragma code_seg(".text$0089AFD4")
static __declspec(noinline) unsigned short CmapFormat4_0089AFD4(unsigned short ch, cmapClass_0089AFD4 *c)
{
    unsigned char *p = c->recs[c->chosen]->offset + c->data + 6;
    unsigned short hi8;
    unsigned short segCountX2 = RD16(p);
    unsigned short endCode;
    unsigned short idx;
    unsigned short lo, hi, mid;
    p += 6;
    if (segCountX2 > 14)
    {
        lo = 0;
        hi = segCountX2 - 2;
        do
        {
            mid = (unsigned short)((hi + lo) >> 1) & 0xFFFE;
            if (ch > BE16(p + mid))
            {
                lo = mid + 2;
            }
            else
            {
                hi = mid;
            }
        }
        while (hi - lo > 12);
        p += lo;
    }
    do
    {
        endCode = RD16(p);
    }
    while (ch > endCode);
    p += segCountX2;
    {
        unsigned short start = BE16(p);
        idx = 0;
        if (ch >= start)
        {
            unsigned short idDelta;
            unsigned short rangeOff;
            unsigned short segStep = segCountX2;
            idx = ch - start;
            p += segStep;
            idDelta = BE16(p);
            p += segStep;
            rangeOff = BE16(p);
            if (rangeOff == 0)
            {
                idx = idDelta + ch;
            }
            else
            {
                unsigned char *q = p + rangeOff + idx * 2;
                if (q >= c->data + c->size)
                {
                    return 0;
                }
                idx = BE16(q) + idDelta;
            }
        }
    }
    if ((unsigned short)idx < c->numGlyphs)
    {
        return (unsigned short)idx;
    }
    return 0;
}

// cmap format 6 (trimmed table)
#pragma code_seg(".text$0089B0CE")
static __declspec(noinline) unsigned short CmapFormat6_0089AFD4(unsigned short code, cmapClass_0089AFD4 *cm)
{
	unsigned char *p = cm->data + cm->recs[cm->chosen]->offset + 6;
	unsigned short first, count, glyph;
	first = *p++;
	first = (unsigned short)((first << 8) | *p++);
	glyph = 0;
	code -= first;
	count = *p++;
	count = (unsigned short)((count << 8) | *p++);
	if (code < count) {
		unsigned char *g = p + code * 2;
		glyph = (unsigned short)((g[0] << 8) | g[1]);
	}
	if (glyph < cm->numGlyphs)
		return glyph;
	return 0;
}
#pragma code_seg()

// Anchor: keeps the register-convention statics referenced (their real caller, the format dispatcher
// 0x0089CCD0, also calls the format 2 lookup 0x0089CBC4, which is still a near miss).
template<int N> struct cCmapAnchor_0089AFD4
{
	static __declspec(noinline) unsigned short Run(unsigned short code, cmapClass_0089AFD4 *cm)
	{
		if (cm->format == 4)
			return CmapFormat4_0089AFD4(code, cm);
		if (cm->format == 6)
			return CmapFormat6_0089AFD4(code, cm);
		return 0;
	}
};
template struct cCmapAnchor_0089AFD4<0>;
