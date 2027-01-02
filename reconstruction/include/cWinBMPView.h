#ifndef SC4_CWINBMPVIEW_H
#define SC4_CWINBMPVIEW_H
// The window that shows a picture larger or smaller than it is, with zoom and scrolling.
// cIWinBMPView: its interface (ID 0x841471b9, 0x007BFEE0). cWinBMPView (0x140 bytes): the window. cWinBMPViewGVExtra (0x180 bytes): the one in the snapshot
// album, which has a large and a small form.
// Names of the classes, and of the functions marked "Mac", are those of the Mac builds. Other names are ours, those of fields too.
// Slots: the class tables 0x00ABA770, 0x00ABA740 (+0xd8) and 0x00ABA700 (+0xfc) of cWinBMPView, 0x00AB9980, 0x00AB9950 and 0x00AB9910 of cWinBMPViewGVExtra.
#include <stddef.h>
#include "cGZWinBMP.h"
#include "cRZTimer.h"

class cIGZString;

class cIWinBMPView
{
public:
	enum Alignment   // Mac; the names of the values are ours, 0x007C0390
	{
		kAlignTopLeft = 0,
		kAlignCenter = 1
	};

	virtual bool SetZoom(float zoom) = 0;   // slot 0, 0x007C0830, Mac
	virtual bool MultiplyZoom(float factor) = 0;   // 0x007BFC30
	virtual bool DivideZoom(float divisor) = 0;   // 0x007BFC50, false if the divisor is below the smallest zoom
	virtual bool SetZoomRangeMinMax(float smallest, float largest) = 0;   // 0x007BFBE0, Mac; within 0.25 and 256
	virtual bool SetOrigin(int32_t x, int32_t y) = 0;   // 0x007C0930, Mac
	virtual bool CenterOnImagePixel(int32_t x, int32_t y) = 0;   // slot 5, 0x007C0960, Mac
	virtual bool CenterOnWindowPixel(int32_t x, int32_t y) = 0;   // 0x007BFC80
	virtual bool WindowPixelToImagePixel(int32_t x, int32_t y, int32_t &imageX, int32_t &imageY) = 0;   // 0x007BFCC0, Mac
	virtual bool Scroll(int32_t x, int32_t y) = 0;   // 0x007C0A70, 1 and -1 move by 1/32 of the picture, other values by that many pixels
	virtual void SetScrollInterval(uint32_t milliseconds) = 0;   // 0x007B62D0
	virtual void GetBMP(cIGZBuffer *&bitmap) = 0;   // slot 10, 0x007B62E0, not counted
	virtual void SetBMP(cIGZBuffer *bitmap) = 0;   // 0x007B6790, Mac
	virtual bool SetBMPFromFile(const cIGZString &path) = 0;   // 0x007C1670, Mac
	virtual void FreeMemory(void *memory) = 0;   // 0x007BFDD0, Mac
	virtual uint32_t GetImageWidth() = 0;   // 0x007B62F0, 0 without a picture
	virtual uint32_t GetImageHeight() = 0;   // slot 15, 0x007B6310
};

class cWinBMPView : public cGZWinBMP, public cIWinBMPView
{
public:
	cWinBMPView();   // 0x007C0120, Mac

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x007BFEE0, Mac
	virtual bool DoMessage(cGZMessage &message);   // 0x007BFDE0, Mac
	virtual bool Init();   // 0x007C0790, Mac
	virtual bool Shutdown();   // 0x007BF9D0, Mac
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x007C07D0
	virtual bool GZPaint();   // 0x007C0220, Mac
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x007BFA30, Mac
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x00505BE0, Mac
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x007BFB30, Mac
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x007BFB60, Mac
	virtual bool GZOnMouseUpR(int32_t x, int32_t y, uint32_t flags);   // 0x007BFBA0, Mac
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x0049C7B0, Mac
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x007BFBD0, Mac
	virtual ~cWinBMPView();   // 0x007C01D0
	virtual void SetAlignment(Alignment alignment);   // slot 151, 0x007C0800, Mac
	virtual void SetFitImage(bool fit);   // 0x007BFA00
	virtual void SetZoomByKeys(bool enable);   // 0x007BFA10
	virtual void SetMoveByUser(bool enable);   // 0x007BFA20
	virtual void RemoveBMP();   // slot 155, 0x007BFD40

	virtual bool SetZoom(float zoom);
	virtual bool MultiplyZoom(float factor);
	virtual bool DivideZoom(float divisor);
	virtual bool SetZoomRangeMinMax(float smallest, float largest);
	virtual bool SetOrigin(int32_t x, int32_t y);
	virtual bool CenterOnImagePixel(int32_t x, int32_t y);
	virtual bool CenterOnWindowPixel(int32_t x, int32_t y);
	virtual bool WindowPixelToImagePixel(int32_t x, int32_t y, int32_t &imageX, int32_t &imageY);
	virtual bool Scroll(int32_t x, int32_t y);
	virtual void SetScrollInterval(uint32_t milliseconds);
	virtual void GetBMP(cIGZBuffer *&bitmap);
	virtual void SetBMP(cIGZBuffer *bitmap);   // 0x007C0B50, the slot of both interfaces
	virtual bool SetBMPFromFile(const cIGZString &path);
	virtual void FreeMemory(void *memory);
	virtual uint32_t GetImageWidth();
	virtual uint32_t GetImageHeight();

	void CalculateAllMetrics();   // 0x007C0390, Mac
	using cGZWinBMP::GetBMP;
	using cGZWinBMP::SetArea;

	bool zoomsByKeys;           // +0x100, keys + and - of the number pad, GZOnKeyDown()
	bool movesByUser;           // +0x101, arrow keys and left mouse button, GZOnKeyDown(), GZOnMouseDownL()
	bool fitsImage;             // +0x102, SetBMPFromFile() replaces a picture that is wider or taller than the window by a copy of the window's size; the zoom stays
	float smallestZoom;         // +0x104, SetZoomRangeMinMax()
	float largestZoom;          // +0x108
	uint32_t field_0x10c;       // +0x10c, the constructor does not set it
	Alignment alignment;        // +0x110
	float zoom;                 // +0x114
	cRZRect pictureArea;        // +0x118, where the whole picture would be in the window, CalculateAllMetrics()
	int32_t originX;            // +0x128, SetOrigin()
	int32_t originY;            // +0x12c
	int32_t mouseDownX;         // +0x130, GZOnMouseDownR()
	int32_t mouseDownY;         // +0x134
	uint32_t lastScrollTime;    // +0x138, DoMessage()
	uint32_t scrollInterval;    // +0x13c, 20
};

class cWinBMPViewGVExtra : public cWinBMPView
{
public:
	cWinBMPViewGVExtra();   // 0x007B6870, Mac

	virtual bool DoMessage(cGZMessage &message);   // 0x007B6500, Mac
	virtual bool Init();   // 0x007B6940, Mac
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x007B6970, Mac; a double click changes the size
	virtual ~cWinBMPViewGVExtra();   // 0x007B68F0

	void SetAreas(const cRZRect &smallArea, const cRZRect &largeArea);   // 0x007B6330
	void SetShouldFitImageAtSizeIn(bool fit);   // 0x007B6380, Mac
	bool SetSizeInOut(bool sizeIn);   // 0x007B63D0, Mac; tells the notification target with the message 0x9127484a

	bool shouldFitImageAtSizeIn;   // +0x140
	bool isSizeIn;                 // +0x141, the small form
	cRZRect areaSizeIn;            // +0x144, SetAreas()
	cRZRect areaSizeOut;           // +0x154
	uint32_t field_0x164;          // +0x164, the constructor does not set it
	cRZTimer clickTimer;           // +0x168, time since the last click, GZOnMouseDownL()

private:
	struct CheckLayout;
};

struct cWinBMPViewGVExtra::CheckLayout
{
	typedef char AtZoomsByKeys[offsetof(cWinBMPView, zoomsByKeys) == 0x100 ? 1 : -1];
	typedef char AtPictureArea[offsetof(cWinBMPView, pictureArea) == 0x118 ? 1 : -1];
	typedef char BaseSize[sizeof(cWinBMPView) == 0x140 ? 1 : -1];
	typedef char AtTimer[offsetof(cWinBMPViewGVExtra, clickTimer) == 0x168 ? 1 : -1];
	typedef char Size[sizeof(cWinBMPViewGVExtra) == 0x180 ? 1 : -1];
};

#endif
