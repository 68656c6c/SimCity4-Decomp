#ifndef SC4_CIGZFONT_H
#define SC4_CIGZFONT_H
// cIGZFont: a font of the framework: its style, size and colour, text measuring and drawing, 57 slots. Names and order: gzcom-dll (LGPL 2.1,
// https://github.com/nsgomez/gzcom-dll), work/gx/classtables/interfaces.tsv; the Mac symbols of the methods of cGZFont (vtable 0x00AC55D8) agree in name and
// arguments in every slot but 45, for which there is none. cGZFont's own methods begin with its destructor in slot 57. const as in the Mac symbols.
// The program differs from gzcom-dll in the results of slots 23, 24 and 45, see there.
// A text is 16-bit characters for code page 16 and bytes for every other one (8 is UTF-8). Lengths and counts are in these units.
// Slots 51 and 52: position is in and out. If given, it says where to begin, and then where the text ended.
#include "gzcom.h"

class cIGZFontRenderer;
class cIGZString;
struct cRZPoint;
struct cRZRect;

class cIGZFont : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void GetName(cIGZString &name) const = 0;   // slot 5
	// Overloads in reverse order, as cl lays them out.
	virtual int32_t GetStyle() const = 0;   // slot 7
	virtual bool GetStyle(int32_t style) const = 0;   // slot 6; whether all these style bits are set
	virtual void SetStyle(int32_t style, bool set) = 0;
	virtual int32_t GetType() const = 0;
	virtual uint32_t GetSize() const = 0;   // slot 10
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetFontColor() const = 0;
	virtual uint32_t GetFontBackgroundColor() const = 0;
	virtual void SetFontColor(uint32_t color, uint32_t backgroundColor) = 0;
	virtual int32_t GetAntialiasing() = 0;   // slot 15
	virtual void SetAntialiasing(int32_t mode) = 0;
	virtual float GetAntialiasingGammaCorrection() = 0;
	virtual void SetAntialiasingGammaCorrection(float gamma) = 0;
	virtual float GetAntialiasingSharpness() = 0;
	virtual void SetAntialiasingSharpness(float sharpness) = 0;   // slot 20
	virtual void GetFilePath(cIGZString &path) const = 0;
	virtual void SetFilePath(const cIGZString &path) = 0;
	virtual bool GetCodePage(int32_t &codePage) const = 0;   // slot 23; bool: 0x0089666A sets al
	virtual bool SetCodePage(int32_t codePage) = 0;   // slot 24; bool: 0x00896678 sets al
	virtual bool IsCodePageAvailable(int32_t codePage) = 0;   // slot 25
	virtual bool IsCharEncodingAvailable(int32_t encoding) = 0;
	virtual bool IsCharAvailable(void *text, uint32_t length) = 0;
	virtual bool PreloadChars(void *text, uint32_t length) = 0;
	virtual void GetScaling(float &x, float &y) const = 0;
	virtual void SetScaling(float x, float y) = 0;   // slot 30
	virtual void GetAdvanceScaling(float &x, float &y) const = 0;
	virtual void SetAdvanceScaling(float x, float y) = 0;
	virtual void GetSpacingAdjustment(int32_t &x, int32_t &y) const = 0;
	virtual void SetSpacingAdjustment(int32_t x, int32_t y) = 0;
	virtual int32_t GetLineHeight() = 0;   // slot 35
	virtual int32_t CharWidth(const void *text, uint32_t length) = 0;
	virtual int32_t CharHeight(const void *text, uint32_t length) = 0;
	virtual int32_t GetSizeAboveBaseline() = 0;
	virtual int32_t GetSizeBelowBaseline() = 0;
	virtual int32_t GetAdvanceWidth(const void *text, uint32_t length) = 0;   // slot 40
	virtual uint32_t CalculateWordsToFitInWidth(const void *text, uint32_t length, uint32_t width, uint32_t *fittedWidth, int32_t wrapMode) = 0;   // slot 41; wrapMode: the enum cIGZFont::WordWrapMode in the Mac symbols, its names are not known
	virtual uint32_t CalculateCharsToFitInWidth(const void *text, uint32_t length, uint32_t width, uint32_t *fittedWidth) = 0;
	virtual uint32_t CalculateNumberOfLines(const void *text, uint32_t length, uint32_t width) = 0;
	virtual uint32_t CalculateWidthOfLines(const void *text, uint32_t length, uint32_t height) = 0;
	// Overloads in reverse order, as cl lays them out.
	virtual void CalculateTextArea(const void *text, uint32_t length, cRZRect &area, bool multiLine, bool multiLineHeightOnly) = 0;   // slot 46
	virtual bool CalculateTextArea(const void *text, uint32_t length, cRZRect &area, int32_t, int32_t, int32_t) = 0;   // slot 45; bool: 0x008973D4 sets al, 0x00798710 tests it
	virtual void TextArea(const void *text, uint32_t length, cRZRect &area) = 0;   // slot 47
	virtual uint32_t GetStringWidth(const void *text, uint32_t length) = 0;
	virtual uint32_t GetStringVisibleWidth(const void *text, uint32_t length, uint32_t &visibleLength) = 0;
	virtual uint32_t FormatForEllipsis(cIGZString &text, const cIGZString &ellipsis, const cRZRect &area, bool skipCalculations) = 0;   // slot 50; shortens text in place, returns the length it had
	virtual bool DrawTextLine(void *surface, int32_t x, int32_t y, const void *text, uint32_t length, uint32_t color, uint32_t backgroundColor, const cRZRect *clip, cRZPoint *position) = 0;
	virtual bool DrawTextParagraph(void *surface, const cRZRect &area, const void *text, uint32_t length, int32_t format, uint32_t color, uint32_t backgroundColor, const cRZRect *clip, cRZPoint *position) = 0;
	virtual cIGZFontRenderer *GetRenderer() const = 0;
	virtual void SetRenderer(cIGZFontRenderer *renderer) = 0;
	virtual bool LockSurfaceForFontUse(void *surface) = 0;   // slot 55
	virtual bool UnlockSurfaceForFontUse(void *surface) = 0;
};

#endif
