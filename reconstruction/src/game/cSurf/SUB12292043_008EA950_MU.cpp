// cSurf::StretchBlit: scaled blit of a source image into the surface with 32.32 fixed-point
// steps, clipped to the surface; picks one of five span blitters from the format table and
// clears the touched cells of the dirty grid. FmtLookup is its file-static table helper.
#pragma optimize("a", on)   // no aliasing, as in cTriangleQueue of the same library: FmtLookup loads both values before it stores them
typedef unsigned int u32;

struct sFmtRec_008EA950 { u32 key0, key1, a, b, o0, o1, o2, o3, o4; };   // 0x24 bytes at 0x00ACC800
extern sFmtRec_008EA950 gFmtTab_008EA950[8];                                       // 0x00ACC800

void BuildPixelTables_008EA950();   // 0x008EA4E0
void Fn8D1030_008EA950(void *, int, int, int, int, int);   // 0x008D1030
void Fn8D1A30_008EA950(void *, int, int, int, int, int);   // 0x008D1A30
extern void Nop407990_008EA950();   // 0x00407990

typedef void (*PFnStretch)(char *dst, int pitch, int src, int srcPitch, int w, int h,
                           u32 uFrac, int duInt, u32 duFrac, u32 vFrac, int dvInt, u32 dvFrac,
                           u32 mask, bool keyed);
typedef void (*PFnStretchC)(char *dst, int pitch, int src, int srcPitch, int w, int h,
                            u32 uFrac, int duInt, u32 duFrac, u32 vFrac, int dvInt, u32 dvFrac,
                            u32 mask, bool keyed, u32 color);

#pragma code_seg(".text$008EA740")
static __declspec(noinline) void FmtLookup_008EA950(int k0, u32 k1, PFnStretch *p0, PFnStretchC *p1, PFnStretch *p2,
                                           PFnStretchC *p3, PFnStretchC *p4, int *bpp, u32 *mask)
{
	u32 i;
	for (i = 0; i < 8; i++)
	{
		if (gFmtTab_008EA950[i].key0 == (u32)k0 && gFmtTab_008EA950[i].key1 == k1)
		{
			*p0 = (PFnStretch)gFmtTab_008EA950[i].o0;
			*p1 = (PFnStretchC)gFmtTab_008EA950[i].o1;
			*p2 = (PFnStretch)gFmtTab_008EA950[i].o2;
			*p3 = (PFnStretchC)gFmtTab_008EA950[i].o3;
			*p4 = (PFnStretchC)gFmtTab_008EA950[i].o4;
			*bpp = (int)gFmtTab_008EA950[i].a;
			*mask = gFmtTab_008EA950[i].b;
			return;
		}
	}
	*p0 = (PFnStretch)Nop407990_008EA950;
	*p1 = (PFnStretchC)Nop407990_008EA950;
	*p2 = (PFnStretch)Nop407990_008EA950;
	*p3 = (PFnStretchC)Nop407990_008EA950;
	*p4 = (PFnStretchC)Nop407990_008EA950;
	*bpp = 1;
	*mask = 0;
}

#pragma code_seg(".text$008EA800")
void TexConvertRect_008EA950(void *dst, int a1, int a2, int a3, int w, int h, int fmt, int a7, int a8, int a9)
{
	if (w > 0 && h > 0)
	{
		switch (fmt)
		{
		case 7:
		case 8:
			if (w < 4) w = 4;
			if (h < 4) h = 4;
			if (a3 < 4) a3 = 4;
			Fn8D1030_008EA950(dst, a1, a2, a3 >> 2, w >> 2, h >> 2);
			return;
		case 9:
			if (w < 4) w = 4;
			if (h < 4) h = 4;
			if (a3 < 4) a3 = 4;
			Fn8D1A30_008EA950(dst, a1, a2, a3 >> 2, w >> 2, h >> 2);
			return;
		}
		PFnStretch copy, scale;
		PFnStretchC tint, tintKeyed, blend;
		int bytesPerPixel;
		u32 mask;
		BuildPixelTables_008EA950();
		FmtLookup_008EA950(fmt, a7, &copy, &tint, &scale, &tintKeyed, &blend, &bytesPerPixel, &mask);
		copy((char *)dst, a1, a2, bytesPerPixel * a3, w, h, 0, 1, 0, 0, 1, 0, 0, false);
	}
}

struct cSurf_008EA950
{
	char pad_0x0[0xa8];
	char *base;          // 0xA8
	int pitch;           // 0xAC
	char pad_0xb0[0x198 - 0xb0];
	int srcStride;       // 0x198
	int width;           // 0x19C
	int height;          // 0x1A0
	char pad_0x1a4[0x3ec - 0x1a4];
	u32 *grid;           // 0x3EC
	char pad_0x3f0[0x410 - 0x3f0];
	int gridStride;      // 0x410

	void Fn8E0100();     // 0x008E0100
	void StretchBlit(int x, int y, int w, int h, int sw, int sh, int fmt, u32 mask, int src, bool keyed,
	                 const void *key, u32 color, bool f12, bool f13);   // 0x008EA950
};

#pragma code_seg(".text$008EA950")
void cSurf_008EA950::StretchBlit(int x, int y, int w, int h, int sw, int sh, int fmt, u32 mask, int src, bool keyed,
                        const void *key, u32 color, bool f12, bool f13)
{
	if (sw <= 0 || sh <= 0 || w <= 0 || h <= 0)
		return;
	if (x <= -w || y <= -h)
		return;
	int dw = width;
	if (x >= dw)
		return;
	int dh = height;
	if (y >= dh)
		return;
	if (!color)
		return;
	PFnStretch f0, f2;
	PFnStretchC f1, f3, f4;
	BuildPixelTables_008EA950();
	FmtLookup_008EA950(fmt, mask, &f0, &f1, &f2, &f3, &f4, &fmt, &mask);
	if (keyed)
	{
		switch (fmt)
		{
		case 2:
			mask &= *(const unsigned short *)key;
			break;
		case 3:
			mask &= *(const unsigned short *)key + (((const unsigned char *)key)[3] << 16);
			break;
		case 4:
			mask &= *(const u32 *)key;
			break;
		}
	}
	__int64 su = ((__int64)sw << 32) / w;
	__int64 sv = ((__int64)sh << 32) / h;
	int duInt = (int)(su >> 32);
	u32 duFrac = (u32)su;
	int dvInt = (int)(sv >> 32);
	u32 dvFrac = (u32)sv;
	__int64 u0 = su / 2;
	__int64 v0 = sv / 2;
	if (x < 0)
	{
		u0 += (__int64)(-x) * su;
		w += x;
		x = 0;
	}
	if (y < 0)
	{
		v0 += (__int64)(-y) * sv;
		h += y;
		y = 0;
	}
	if (x + w > dw)
		w = dw - x;
	if (y + h > dh)
		h = dh - y;
	int srcAddr = ((int)(v0 >> 32) * srcStride + (int)(u0 >> 32)) * fmt + src;
	char *dst = base + y * pitch + x * 4;
	Fn8E0100();
	if (f13)
		f2(dst, pitch, srcAddr, srcStride * fmt, w, h, (u32)u0, duInt, duFrac,
		   (u32)v0, dvInt, dvFrac, mask, keyed);
	else if ((color & 0xffffff) != 0xffffff)
		f4(dst, pitch, srcAddr, srcStride * fmt, w, h, (u32)u0, duInt, duFrac,
		   (u32)v0, dvInt, dvFrac, mask, keyed, color);
	else if (f12)
		f3(dst, pitch, srcAddr, srcStride * fmt, w, h, (u32)u0, duInt, duFrac,
		   (u32)v0, dvInt, dvFrac, mask, keyed, color);
	else if (color == 0xffffffff)
		f0(dst, pitch, srcAddr, srcStride * fmt, w, h, (u32)u0, duInt, duFrac,
		   (u32)v0, dvInt, dvFrac, mask, keyed);
	else
		f1(dst, pitch, srcAddr, srcStride * fmt, w, h, (u32)u0, duInt, duFrac,
		   (u32)v0, dvInt, dvFrac, mask, keyed, color);
	int firstColumn = x >> 4;
	int lastColumn = (x + w - 1) >> 4;
	int lastRow = (y + h - 1) >> 4;
	for (int row = y >> 4; row <= lastRow; row++)
	{
		if (firstColumn <= lastColumn)
		{
			u32 *cell = &grid[gridStride * row + firstColumn];
			for (int column = firstColumn; column <= lastColumn; column++)
				*cell++ = 0;
		}
	}
}
#pragma code_seg()
