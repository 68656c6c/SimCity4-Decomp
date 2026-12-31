#ifndef SC4_CGZWINSCROLLBAR2_H
#define SC4_CGZWINSCROLLBAR2_H
// cGZWinScrollbar2: the scroll bar with images for its arrows, track and thumb. Vtables 0x00AE40F0, +0xD8 0x00AE4088; 0x154 bytes
// (constructor 0x009D9445). Bases: Mac hierarchy. Method names: the Mac build (names/mac64_pairs.tsv); the names of the fields are ours.
#include <stddef.h>
#include "cGZWin.h"
#include "cIGZWinScrollbar2.h"
#include "cRZAutoRefCount.h"
#include "cRZCallbackTimer.h"

class cGZWinScrollbar2 : public cGZWin, public cIGZWinScrollbar2
{
public:
	// what PickPart finds; our names
	enum { kPartNone = 0, kPartFirstArrow = 1, kPartPageBack = 2, kPartPageForward = 3, kPartLastArrow = 4, kPartThumb = 5 };
	// bits of layoutFlags; our names
	enum { kImagesChanged = 1, kPositionsChanged = 2 };
	enum { kMessageRepeat = 0x8B443261, kMessageValueChanged = 0x4B42DCC7 };   // our names

	cGZWinScrollbar2();                                         // 0x009D9445
	virtual ~cGZWinScrollbar2();                                // 0x009D8004, deleting 0x009D951B

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009D7D6A
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);                    // 0x009D7F1D
	virtual bool Init();                                        // 0x009D9537
	virtual bool Shutdown();                                    // 0x009D8062
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009D8423
	virtual bool GZPaint();                                     // 0x009D86D9
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009D918A
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);     // 0x009D9303
	virtual bool GZOnMouseExit(cIGZWin *next);                  // 0x009D7EF3
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);    // 0x009D934D
	virtual cIGZWin *AsIGZWin();                                // 0x0095BA6F
	virtual bool SetOrientation(int32_t orientation);           // 0x009D7DB1
	virtual bool GetOrientation(int32_t &orientation) const;    // 0x009D7DD2
	virtual bool SetValue(int32_t value, bool notify);          // 0x009D7DE1
	virtual int32_t GetValue() const;                           // 0x009D7E63
	virtual bool GetValue(int32_t &value) const;                // 0x009D7E67
	virtual bool SetMinimumValue(int32_t value);                // 0x009D7E75
	virtual bool GetMinimumValue(int32_t &value) const;         // 0x009C48C0
	virtual bool SetMaximumValue(int32_t value);                // 0x009D7EA6
	virtual bool GetMaximumValue(int32_t &value) const;         // 0x009D7ED7
	virtual bool SetVisibleRange(int32_t value);                // 0x009D848E
	virtual bool GetVisibleRange(int32_t &value) const;         // 0x009329A0
	virtual bool SetPageOverlapRange(int32_t value);            // 0x009D84D4
	virtual bool GetPageOverlapRange(int32_t &value) const;     // 0x00932A04
	virtual bool SetIncrementDelta(int32_t value);              // 0x009D84F3
	virtual bool GetIncrementDelta(int32_t &value) const;       // 0x009D7EE5
	virtual bool SetArrowsImage(cIGZBuffer *image);             // 0x009D8512
	virtual cIGZBuffer *GetArrowsImage() const;                 // 0x009D8539
	virtual bool SetContainerImage(cIGZBuffer *image);          // 0x009D853D
	virtual cIGZBuffer *GetContainerImage() const;              // 0x009D8564
	virtual bool SetThumbImage(cIGZBuffer *image);              // 0x009D8568
	virtual cIGZBuffer *GetThumbImage() const;                  // 0x009D858F
	virtual bool GetMinimumSize(cRZSize &size) const;           // 0x009D8593

	static void __cdecl TimerCallback(void *window);            // 0x009D7FDB
	void CalcImageSizes();                                      // 0x009D80AD
	void CalcPositions();                                       // 0x009D8343
	int32_t PickPart(int32_t x, int32_t y);                     // 0x009D85BC

	int32_t value;                             // +0xDC
	int32_t minimum;                           // +0xE0
	int32_t maximum;                           // +0xE4
	int32_t pageSize;                          // +0xE8, the visible range
	int32_t pageOverlap;                       // +0xEC, a page step is pageSize less this
	int32_t lineSize;                          // +0xF0, the increment
	cRZAutoRefCount<cIGZBuffer> arrowImage;    // +0xF4
	cRZAutoRefCount<cIGZBuffer> trackImage;    // +0xF8, the image of the container
	cRZAutoRefCount<cIGZBuffer> thumbImage;    // +0xFC
	int32_t arrowSize;                         // +0x100
	int32_t trackCap;                          // +0x104
	int32_t trackMiddle;                       // +0x108
	int32_t thumbCap;                          // +0x10C
	int32_t thumbMiddle;                       // +0x110
	int32_t fixedWidth;                        // +0x114
	int32_t fixedHeight;                       // +0x118
	int32_t thumbPosition;                     // +0x11C
	int32_t thumbSize;                         // +0x120
	int32_t dragOffset;                        // +0x124
	uint8_t layoutFlags;                       // +0x128
	uint8_t vertical;                          // +0x129
	uint8_t hoverPart;                         // +0x12A
	uint8_t pressedPart;                       // +0x12B
	cRZCallbackTimer repeatTimer;              // +0x12C
};

struct cGZWinScrollbar2Layout
{
	typedef char AtArrowImage[offsetof(cGZWinScrollbar2, arrowImage) == 0xf4 ? 1 : -1];
	typedef char AtLayoutFlags[offsetof(cGZWinScrollbar2, layoutFlags) == 0x128 ? 1 : -1];
	typedef char Size[sizeof(cGZWinScrollbar2) == 0x154 ? 1 : -1];
};

#endif
