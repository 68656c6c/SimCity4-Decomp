#ifndef SC4_CGZWINBMP_H
#define SC4_CGZWINBMP_H
// cGZWinBMP: a window with a picture (Mac build symbols). cGZWin is the first base, the interface cIGZWinBMP the second at +0xD8; own members from +0xDC.
// SetSourceBufferAreaFromWindowArea: the Mac editions (work/gx/winmac.tsv). Names of members are ours.
#include <string>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cIGZWinBMP.h"

class cGZWinBMP : public cGZWin, public cIGZWinBMP
{
public:
	cGZWinBMP();   // 0x009BC4BA
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009BC0B8 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009BC06A
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);   // 0x009BC199
	virtual bool Init();   // 0x009BC52D
	virtual bool Shutdown();   // 0x009BC097
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);   // 0x009BC251
	virtual bool GZPaint();   // 0x009BC325
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009BC21D
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC237
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009BC2A6
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009BC2D0
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009BC27C
	virtual ~cGZWinBMP();   // 0x009BC2FA
	virtual cIGZWin *AsIGZWin();
	virtual void SetBMP(cIGZBuffer *bitmap);   // 0x009BC57E
	virtual bool GetBMP(uint32_t iid, void **outPtr) const;   // 0x009BC0BD
	virtual void SetAlphaBlending(bool enable, float alpha);   // 0x009BC0CF
	virtual void GetAlphaBlending(bool &enable, float &alpha) const;   // 0x009BC0EE
	virtual void SetImageArea(cRZRect &area);   // 0x009BC103
	virtual void GetImageArea(cRZRect &area) const;   // 0x009BC15F
	virtual bool GetWinBMPFlag(int32_t flag) const;   // 0x009BC171
	virtual void SetWinBMPFlag(int32_t flag, bool value);   // 0x009BC181
	void SetSourceBufferAreaFromWindowArea(const cRZRect *area);   // 0x009BC447

protected:
	cIGZBuffer *bitmap;     // +0xDC
	bool alphaBlending;     // +0xE0
	float alpha;            // +0xE4
	cRZRect imageArea;      // +0xE8
	uint32_t bmpFlags;      // +0xF8
};

#endif
