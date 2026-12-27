// flags: o1
// cGZFont_00899AAB::cGZFont_00899AAB (0x00899AAB)
#include <vector>
#include <list>
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

void *operator new(size_t size);   // 0x005E55E0

class cGZFontFace_00899AAB
{
public:
	cGZFontFace_00899AAB();   // 0x00897FED

	char pad_0x00[0x34];
};

class cIGZString;
class cIGZFontRenderer_00899AAB;
struct cRZRect;
struct cRZPoint;
struct CachedBitmapDataDetail_00899AAB;

class CachedBitmapData_00899AAB
{
public:
	CachedBitmapData_00899AAB();   // 0x00899A89

	char pad_0x00[0x2c];
};

// one positioned glyph of a text line, 0x24 bytes (see DrawTextLine_00899AAB 0x0089A099)
struct GlyphQuad_00899AAB
{
	int left, top, right, bottom;
	const uint8_t *source;
	int pitch;
	int width, height;
	uint32_t character;
};

class cGZFont_00899AAB
{
public:
	cGZFont_00899AAB();
	virtual bool QueryInterface(unsigned long id, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void GetName_00899AAB(cIGZString &name) const;
	virtual unsigned long GetStyle_00899AAB() const;                 // +0x1c: cl puts the later overload first
	virtual bool GetStyle_00899AAB(long mask) const;                 // +0x18
	virtual void SetStyle_00899AAB(long mask, bool on);              // +0x20
	virtual unsigned long GetType_00899AAB() const;
	virtual unsigned long GetSize_00899AAB() const;
	virtual bool SetSize(unsigned long size);
	virtual unsigned long GetFontColor_00899AAB() const;             // +0x30
	virtual unsigned long GetFontBackgroundColor_00899AAB() const;
	virtual void SetFontColor_00899AAB(unsigned long color, unsigned long background);
	virtual long GetAntialiasing_00899AAB();
	virtual void SetAntialiasing_00899AAB(long mode);                // +0x40
	virtual float GetAntialiasingGammaCorrection_00899AAB();
	virtual void SetAntialiasingGammaCorrection_00899AAB(float gamma);
	virtual float GetAntialiasingSharpness_00899AAB();
	virtual void SetAntialiasingSharpness_00899AAB(float sharpness_00899AAB); // +0x50
	virtual void GetFilePath_00899AAB(cIGZString &path) const;
	virtual void SetFilePath_00899AAB(const cIGZString &path);
	virtual bool GetCodePage_00899AAB(long &codePage_00899AAB) const;
	virtual bool SetCodePage_00899AAB(long codePage_00899AAB);                // +0x60
	virtual bool IsCodePageAvailable_00899AAB(long codePage_00899AAB);
	virtual bool IsCharEncodingAvailable_00899AAB(long encoding);
	virtual bool IsCharAvailable_00899AAB(void *text, unsigned long bytes);
	virtual bool PreloadChars_00899AAB(void *text, unsigned long count);   // +0x70
	virtual void GetScaling_00899AAB(float &x, float &y) const;
	virtual void SetScaling_00899AAB(float x, float y);
	virtual void GetAdvanceScaling_00899AAB(float &x, float &y) const;
	virtual void SetAdvanceScaling_00899AAB(float x, float y);       // +0x80
	virtual void GetSpacingAdjustment_00899AAB(long &advance, long &line) const;
	virtual void SetSpacingAdjustment_00899AAB(long advance, long line);
	virtual long GetLineHeight_00899AAB();
	virtual long CharWidth_00899AAB(const void *ch, unsigned long bytes);  // +0x90
	virtual long CharHeight(const void *ch, unsigned long bytes);
	virtual long GetSizeAboveBaseline_00899AAB();
	virtual long GetSizeBelowBaseline_00899AAB();
	virtual long GetAdvanceWidth_00899AAB(const void *ch, unsigned long bytes);   // +0xa0
	virtual unsigned long CalculateWordsToFitInWidth_00899AAB(const void *text, unsigned long count, unsigned long width, unsigned long *used, int wordWrapMode);
	virtual unsigned long CalculateCharsToFitInWidth_00899AAB(const void *text, unsigned long count, unsigned long width, unsigned long *used);
	virtual unsigned long CalculateNumberOfLines_00899AAB(const void *text, unsigned long count, unsigned long width);
	virtual unsigned long CalculateWidthOfLines_00899AAB(const void *text, unsigned long count, unsigned long lines);   // +0xb0
	virtual void CalculateTextArea_00899AAB(const void *text, unsigned long count, cRZRect &area, bool, bool);          // +0xb8
	virtual void CalculateTextArea_00899AAB(const void *text, unsigned long count, cRZRect &area, long, long, long);    // +0xb4, 6 arguments, types not known
	virtual void TextArea_00899AAB(const void *text, unsigned long count, cRZRect &area);
	virtual unsigned long GetStringWidth_00899AAB(const void *text, unsigned long count);   // +0xc0
	virtual unsigned long GetStringVisibleWidth_00899AAB(const void *text, unsigned long count, unsigned long &width);
	virtual void FormatForEllipsis_00899AAB(cIGZString &out, const cIGZString &text, const cRZRect &area, bool);
	virtual bool DrawTextLine_00899AAB(void *surface, long x, long y, const void *text, unsigned long count, unsigned long color, unsigned long background, const cRZRect *clip, cRZPoint *pen);
	virtual bool DrawTextParagraph_00899AAB(void *surface, const cRZRect &area, const void *text, unsigned long count, long flags, unsigned long color, unsigned long background, const cRZRect *clip, cRZPoint *pen);   // +0xd0
	virtual cIGZFontRenderer_00899AAB *GetRenderer_00899AAB() const;
	virtual void SetRenderer_00899AAB(cIGZFontRenderer_00899AAB *renderer);
	virtual bool LockSurfaceForFontUse_00899AAB(void *surface);
	virtual bool UnlockSurfaceForFontUse_00899AAB(void *surface);    // +0xe0
	virtual ~cGZFont_00899AAB();
	virtual long GetXOffset_00899AAB(const void *ch, unsigned long bytes);
	virtual CachedBitmapData_00899AAB *GetAppropriateCachedBitmapData_00899AAB();
	virtual CachedBitmapDataDetail_00899AAB *GetCharData_00899AAB(unsigned long ch);   // +0xf0
	virtual CachedBitmapDataDetail_00899AAB *AddCharData_00899AAB(unsigned long ch, CachedBitmapData_00899AAB *page);
	virtual bool CopyGlyphToSourceData_00899AAB(CachedBitmapData_00899AAB *page, CachedBitmapDataDetail_00899AAB *glyph, long x, long y,
		const unsigned char *src, unsigned long width, unsigned long rows, unsigned long pitch, unsigned long format);
	virtual bool ReallocateSourceData_00899AAB(CachedBitmapData_00899AAB *page, unsigned long width, unsigned long height);   // +0xfc

	bool ready_00899AAB;                                // +0x04
	int refCount;                              // +0x08
	cRZString path;                            // +0x0c
	cRZString name;                            // +0x20
	uint32_t type;                             // +0x34, 2 for a fixed pitch font
	uint32_t size;                             // +0x38
	uint32_t height;                           // +0x3c, line gap + ascender - descender
	uint32_t style;                            // +0x40
	uint32_t fontColor_00899AAB;                        // +0x44
	uint32_t fontBackgroundColor_00899AAB;              // +0x48
	uint32_t antialiasing_00899AAB;                     // +0x4c
	uint32_t noBackgroundAntialiasing_00899AAB;         // +0x50, used by DrawTextLine_00899AAB without a background colour
	float gammaCorrection_00899AAB;                     // +0x54
	float sharpness_00899AAB;                           // +0x58
	std::vector<uint8_t> remap;                // +0x5c, freed by the destructor 0x0089893F, read by 0x00897748
	float scaleX_00899AAB;                              // +0x68
	float scaleY_00899AAB;                              // +0x6c
	float advanceScale_00899AAB;                        // +0x70
	int advanceSpacing_00899AAB;                        // +0x74
	int lineSpacing_00899AAB;                           // +0x78
	uint32_t codePage_00899AAB;                         // +0x7c
	int lockCount;                             // +0x80
	int ascent_00899AAB;                                // +0x84
	int lineGap_00899AAB;                               // +0x88
	cIGZFontRenderer_00899AAB *renderer;                // +0x8c
	std::vector<uint16_t> textBuffers[6];      // +0x90
	std::vector<uint32_t> indices;             // +0xd8, see MakeSubstitutedString 0x00899665
	uint32_t defaultCharacter_00899AAB;                 // +0xe4
	uint32_t defaultGlyph_00899AAB;                     // +0xe8
	cGZFontFace_00899AAB *face_00899AAB;                         // +0xec
	std::vector<GlyphQuad_00899AAB> quads;              // +0xf0
	uint32_t *palette_00899AAB;                         // +0xfc
	std::list<uint32_t *> palettes;            // +0x100
	CachedBitmapData_00899AAB field_0x104;
	CachedBitmapData_00899AAB field_0x130;
};

#pragma code_seg(".text$00899AAB")
cGZFont_00899AAB::cGZFont_00899AAB()
	: ready_00899AAB(false), refCount(0),
	  type(0), size(16), height(16), style(0),
	  fontColor_00899AAB(0), fontBackgroundColor_00899AAB(0), antialiasing_00899AAB(1), noBackgroundAntialiasing_00899AAB(2),
	  gammaCorrection_00899AAB(1.0f), sharpness_00899AAB(0.0f),
	  scaleX_00899AAB(1.0f), scaleY_00899AAB(1.0f), advanceScale_00899AAB(1.0f),
	  advanceSpacing_00899AAB(0), lineSpacing_00899AAB(0),
	  codePage_00899AAB(0), lockCount(0), ascent_00899AAB(0), lineGap_00899AAB(0), renderer(0),
	  defaultCharacter_00899AAB(' '), defaultGlyph_00899AAB(0), face_00899AAB(0), palette_00899AAB(0)
{
	face_00899AAB = new cGZFontFace_00899AAB;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
