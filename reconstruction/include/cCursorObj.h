#ifndef SC4_CCURSOROBJ_H
#define SC4_CCURSOROBJ_H

#include "cRZString.h"

class cIGZGraphicSystem;
class cObjRef;

class cCursorObj
{
public:
	cCursorObj();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void Apply(bool b);
	virtual void ShowCursor(bool b);
	virtual void GetHotSpot(int *x, int *y);
	virtual void SetHotSpot(short x, short y);
	virtual void v9();
	virtual void SetCursorHandle(HCURSOR h);
	virtual void SetImage(cObjRef *o);
	virtual bool GetFlag8();
	virtual void v13();
	virtual ~cCursorObj();

	uint32_t refCount;           // +0x04
	bool hardware;               // +0x08
	cIGZGraphicSystem *gfx;      // +0x0C
	cRZString name;              // +0x10
	cObjRef *image;              // +0x24
	short hotX;                  // +0x28
	short hotY;                  // +0x2A
	HCURSOR cursor;              // +0x2C
};

#endif
