// flags: o1
#include <hash_map>

typedef unsigned long uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef short int16_t;

void *G20NewArray_008962D7(unsigned n);   // 0x005E55E0
void G20DeleteArray_008962D7(void *p);    // 0x005E5620

struct T2K_008962D7
{
	char pad_0x00[0x5c];
	int isFixedPitch;         // +0x5c
	char pad_0x60[0x6c - 0x60];
	int yAscender;            // +0x6c
	char pad_0x70[0x7c - 0x70];
	int yLineGap;             // +0x7c
	int fixedAdvance;         // +0x80
	char pad_0x84[0xd0 - 0x84];
	int xAdvance;             // +0xd0
	char pad_0xd4[0xe0 - 0xd4];
	int fTop26Dot6;           // +0xe0
	int fLeft26Dot6;          // +0xe4
	char pad_0xe8[0x10c - 0xe8];
	uint32_t width;           // +0x10c
	uint32_t height;          // +0x110
	uint32_t rowBytes;        // +0x114
	uint8_t *baseAddr;        // +0x118
};

unsigned short T2K_GetGlyphIndex_008962D7(T2K_008962D7 *t, unsigned short ch, int *errCode);   // 0x0089F4B2
void T2K_RenderGlyph_008962D7(T2K_008962D7 *t, long code, char xFrac, char yFrac, unsigned char grey, unsigned short cmd, int *errCode);   // 0x0089F23B
void T2K_PurgeMemory_008962D7(T2K_008962D7 *t, int level, int *errCode);   // 0x0089E29E

class cIGZString;
class cIGZFontRenderer_008962D7;
struct cRZRect;
struct cRZPoint;

struct CachedBitmapDataDetail_008962D7
{
	void SetSize(int w, int h) { right = w; bottom = h; }
	int left;           // +0x00
	int top;            // +0x04
	int right;          // +0x08
	int bottom;         // +0x0c
	int16_t originX;    // +0x10
	int16_t originY;    // +0x12
	int16_t advance;    // +0x14
	CachedBitmapDataDetail_008962D7() : left(0), top(0), right(0), bottom(0), originX(0), originY(0), advance(0) {}
};



typedef std::hash_map<uint32_t, CachedBitmapDataDetail_008962D7> GlyphMap_008962D7;   // insert_unique 0x008986BF
typedef GlyphMap_008962D7::value_type GlyphEntry_008962D7;

struct CachedBitmapData_008962D7
{
	int unk_0x00;
	uint8_t *bits;      // +0x04
	uint32_t width;     // +0x08
	uint32_t height;    // +0x0c
	uint32_t pitch;     // +0x10
	uint32_t used;      // +0x14
	GlyphMap_008962D7 glyphs;    // +0x18
};

class cGZFontFace_008962D7
{
public:
	uint32_t LookupGlyph(uint32_t id);   // 0x00898EB2

	char pad_0x00[8];
	T2K_008962D7 *t2k;              // +0x08
	char pad_0x0c[0x20 - 0x0c];
	uint16_t renderCmd;    // +0x20
	char pad_0x22[2];
	int encoding;          // +0x24
};

class cGZFont_008962D7
{
public:
	virtual bool QueryInterface(unsigned long id, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void GetName_008962D7(cIGZString &name) const;
	virtual unsigned long GetStyle_008962D7() const;                 // +0x1c: cl puts the later overload first
	virtual bool GetStyle_008962D7(long mask) const;                 // +0x18
	virtual void SetStyle_008962D7(long mask, bool on);              // +0x20
	virtual unsigned long GetType_008962D7() const;
	virtual unsigned long GetSize_008962D7() const;
	virtual bool SetSize(unsigned long size);
	virtual unsigned long GetFontColor_008962D7() const;             // +0x30
	virtual unsigned long GetFontBackgroundColor_008962D7() const;
	virtual void SetFontColor_008962D7(unsigned long color, unsigned long background);
	virtual long GetAntialiasing_008962D7();
	virtual void SetAntialiasing_008962D7(long mode);                // +0x40
	virtual float GetAntialiasingGammaCorrection_008962D7();
	virtual void SetAntialiasingGammaCorrection_008962D7(float gamma);
	virtual float GetAntialiasingSharpness_008962D7();
	virtual void SetAntialiasingSharpness_008962D7(float sharpness); // +0x50
	virtual void GetFilePath_008962D7(cIGZString &path) const;
	virtual void SetFilePath_008962D7(const cIGZString &path);
	virtual bool GetCodePage_008962D7(long &codePage) const;
	virtual bool SetCodePage_008962D7(long codePage);                // +0x60
	virtual bool IsCodePageAvailable_008962D7(long codePage);
	virtual bool IsCharEncodingAvailable_008962D7(long encoding);
	virtual bool IsCharAvailable_008962D7(void *text, unsigned long bytes);
	virtual bool PreloadChars_008962D7(void *text, unsigned long count);   // +0x70
	virtual void GetScaling_008962D7(float &x, float &y) const;
	virtual void SetScaling_008962D7(float x, float y);
	virtual void GetAdvanceScaling_008962D7(float &x, float &y) const;
	virtual void SetAdvanceScaling_008962D7(float x, float y);       // +0x80
	virtual void GetSpacingAdjustment_008962D7(long &advance, long &line) const;
	virtual void SetSpacingAdjustment_008962D7(long advance, long line);
	virtual long GetLineHeight_008962D7();
	virtual long CharWidth_008962D7(const void *ch, unsigned long bytes);  // +0x90
	virtual long CharHeight(const void *ch, unsigned long bytes);
	virtual long GetSizeAboveBaseline_008962D7();
	virtual long GetSizeBelowBaseline_008962D7();
	virtual long GetAdvanceWidth_008962D7(const void *ch, unsigned long bytes);   // +0xa0
	virtual unsigned long CalculateWordsToFitInWidth_008962D7(const void *text, unsigned long count, unsigned long width, unsigned long *used, int wordWrapMode);
	virtual unsigned long CalculateCharsToFitInWidth_008962D7(const void *text, unsigned long count, unsigned long width, unsigned long *used);
	virtual unsigned long CalculateNumberOfLines_008962D7(const void *text, unsigned long count, unsigned long width);
	virtual unsigned long CalculateWidthOfLines_008962D7(const void *text, unsigned long count, unsigned long lines);   // +0xb0
	virtual void CalculateTextArea_008962D7(const void *text, unsigned long count, cRZRect &area, bool, bool);          // +0xb8
	virtual void CalculateTextArea_008962D7(const void *text, unsigned long count, cRZRect &area, long, long, long);    // +0xb4, 6 arguments, types not known
	virtual void TextArea_008962D7(const void *text, unsigned long count, cRZRect &area);
	virtual unsigned long GetStringWidth_008962D7(const void *text, unsigned long count);   // +0xc0
	virtual unsigned long GetStringVisibleWidth_008962D7(const void *text, unsigned long count, unsigned long &width);
	virtual void FormatForEllipsis_008962D7(cIGZString &out, const cIGZString &text, const cRZRect &area, bool);
	virtual bool DrawTextLine_008962D7(void *surface, long x, long y, const void *text, unsigned long count, unsigned long color, unsigned long background, const cRZRect *clip, cRZPoint *pen);
	virtual bool DrawTextParagraph_008962D7(void *surface, const cRZRect &area, const void *text, unsigned long count, long flags, unsigned long color, unsigned long background, const cRZRect *clip, cRZPoint *pen);   // +0xd0
	virtual cIGZFontRenderer_008962D7 *GetRenderer_008962D7() const;
	virtual void SetRenderer_008962D7(cIGZFontRenderer_008962D7 *renderer);
	virtual bool LockSurfaceForFontUse_008962D7(void *surface);
	virtual bool UnlockSurfaceForFontUse_008962D7(void *surface);    // +0xe0
	virtual ~cGZFont_008962D7();
	virtual long GetXOffset_008962D7(const void *ch, unsigned long bytes);
	virtual CachedBitmapData_008962D7 *GetAppropriateCachedBitmapData_008962D7();
	virtual CachedBitmapDataDetail_008962D7 *GetCharData_008962D7(unsigned long ch);   // +0xf0
	virtual CachedBitmapDataDetail_008962D7 *AddCharData(unsigned long ch, CachedBitmapData_008962D7 *page);
	virtual bool CopyGlyphToSourceData_008962D7(CachedBitmapData_008962D7 *page, CachedBitmapDataDetail_008962D7 *glyph, long x, long y,
		const unsigned char *src, unsigned long width, unsigned long rows, unsigned long pitch, unsigned long format);
	virtual bool ReallocateSourceData_008962D7(CachedBitmapData_008962D7 *page, unsigned long width, unsigned long height);   // +0xfc

	char pad_0x04[0x3c - 4];
	uint32_t height;        // +0x3c
	char pad_0x40[0x4c - 0x40];
	int antialiasing;       // +0x4c
	char pad_0x50[0x70 - 0x50];
	float advanceScale;     // +0x70
	char pad_0x74[0xe8 - 0x74];
	uint32_t defaultGlyph;  // +0xe8
	cGZFontFace_008962D7 *face;      // +0xec
};

#pragma code_seg(".text$008962D7")
static __declspec(noinline) uint8_t *MakeBorderMask_008962D7(int width, int height)
{
	uint8_t *mask = (uint8_t *)G20NewArray_008962D7(width * height);
	for (int x = 0; x < width; x++)
	{
		for (int y = 0; y < height; y++)
		{
			uint8_t *p = &mask[x + y * width];
			if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
				*p = 0xff;
			else
				*p = 0;
		}
	}
	return mask;
}
#pragma code_seg()


// cGZFont_008962D7::AddCharData (vtable slot 61): renders a character into the cached bitmap page and records its place;
// a character without a glyph gets a square box of half the font height; two zero width characters get no pixels and no advance.
#pragma code_seg(".text$00898FDC")
CachedBitmapDataDetail_008962D7 *cGZFont_008962D7::AddCharData(uint32_t ch, CachedBitmapData_008962D7 *page)
{
	CachedBitmapDataDetail_008962D7 *result = 0;
	int err = 1;
	uint32_t glyph = 0;
	cGZFontFace_008962D7 *file = face;
	if (file && file->t2k)
	{
		if (ch < 0x80 || (file->encoding != 2 && file->encoding != 3))
		{
			glyph = T2K_GetGlyphIndex_008962D7(file->t2k, ch, &err);
			if (err)
				glyph = 0;
		}
		if (!glyph && ch >= 0x20 && (file->encoding == 2 || file->encoding == 3))
			glyph = file->LookupGlyph(ch);
		if (!glyph)
			glyph = defaultGlyph;
		if (glyph)
		{
			bool blank = false;
			bool grey = antialiasing != 1;
			uint32_t format = grey ? 0x100 : 2;
			T2K_RenderGlyph_008962D7(file->t2k, glyph, 0, 0, grey ? 3 : 0, file->renderCmd, &err);
			if (!err)
			{
				if (!file->t2k->baseAddr)
					blank = true;
				GlyphEntry_008962D7 entry(ch, CachedBitmapDataDetail_008962D7());
				if (blank)
				{
					entry.second.SetSize(0, 0);
				}
				else
				{
					entry.second.SetSize(file->t2k->width, file->t2k->height);
				}
				entry.second.left = page->used;
				entry.second.top = 0;
				entry.second.right += page->used;
				entry.second.originX = file->t2k->fLeft26Dot6 / 64;
				entry.second.originY = (file->t2k->yLineGap + file->t2k->yAscender) / 0x10000 - file->t2k->fTop26Dot6 / 64;
				int advance = file->t2k->isFixedPitch ? file->t2k->fixedAdvance : file->t2k->xAdvance;
				if (advanceScale == 1.0f)
					entry.second.advance = advance / 0x10000;
				else if (advanceScale > 0.98f && advanceScale < 1.0f)
				{
					if (ch == 0x20)
					{
						entry.second.advance = (int16_t)(advance * advanceScale * (1.0f / 65536.0f));
						if (entry.second.advance + 1 > advance / 0x10000)
							entry.second.advance--;
					}
					else
						entry.second.advance = advance / 0x10000;
				}
				else
					entry.second.advance = (int16_t)(advance * advanceScale * (1.0f / 65536.0f));
				if (ch == 0x200b || ch == 0xfeff)
					entry.second.advance = 0;

				if (blank)
					CopyGlyphToSourceData_008962D7(page, &entry.second, page->used, 0, 0, 0, 0, 0, 2);
				else
					CopyGlyphToSourceData_008962D7(page, &entry.second, page->used, 0, file->t2k->baseAddr,
						file->t2k->width, file->t2k->height, file->t2k->rowBytes, format);
				page->glyphs.insert(entry);
				result = GetCharData_008962D7(ch);
				T2K_PurgeMemory_008962D7(file->t2k, 1, &err);
			}
		}
	}
	if (err || !glyph)
	{
		GlyphEntry_008962D7 entry(ch, CachedBitmapDataDetail_008962D7());
		entry.second.bottom = height >> 1;
		entry.second.left = page->used;
		entry.second.right = entry.second.left + (height >> 1);
		entry.second.top = 0;
		entry.second.originX = 0;
		entry.second.originY = 0;
		entry.second.advance = (int16_t)((entry.second.right - entry.second.left) * advanceScale);
		bool blank = false;
		if (ch == 0x200b || ch == 0xfeff)
		{
			entry.second.advance = 0;
			blank = true;
		}
		if (blank)
		{
			CopyGlyphToSourceData_008962D7(page, &entry.second, entry.second.left, 0, 0, 0, 0, 0, 2);
		}
		else
		{
			uint8_t *mask = MakeBorderMask_008962D7(entry.second.right - entry.second.left, entry.second.bottom);
			CopyGlyphToSourceData_008962D7(page, &entry.second, entry.second.left, entry.second.top, mask,
				entry.second.right - entry.second.left, entry.second.bottom - entry.second.top,
				entry.second.right - entry.second.left, 0x100);
			G20DeleteArray_008962D7(mask);
		}
		page->glyphs.insert(entry);
		result = GetCharData_008962D7(ch);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
