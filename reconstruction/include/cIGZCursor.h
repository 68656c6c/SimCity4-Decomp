#ifndef SC4_CIGZCURSOR_H
#define SC4_CIGZCURSOR_H
// cIGZCursor and cIGZCursorManager: a mouse pointer and the list of them. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
// An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"

class cIGZBuffer;
class cIGZString;

class cIGZCursor : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetCursor(bool set) = 0;   // slot 5
	virtual void ShowCursor(bool show) = 0;
	virtual void GetCursorHotSpot(int32_t &x, int32_t &y) = 0;
	virtual void SetCursorHotSpot(int32_t x, int32_t y) = 0;
	virtual bool LoadCursor(const cIGZString &path) = 0;
	virtual void SetCursorHandle(void *handle) = 0;   // slot 10
	virtual void SetCursorBuffer(cIGZBuffer *buffer) = 0;
	virtual bool SystemHasCursorSupport() = 0;
	virtual cIGZBuffer *GetCursorBuffer() = 0;   // slot 13, the last: in both vtables (0x00AC52D4, 0x00AC5310) the destructor follows, not IsLoaded of gzcom-dll
};

class cIGZCursorManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddCursor(cIGZCursor *cursor, uint32_t id) = 0;   // slot 6
	virtual bool AddCursor(const cIGZString &path, uint32_t id) = 0;   // slot 5
	virtual bool RemoveCursor(uint32_t id) = 0;
	virtual cIGZCursor *GetCursor(uint32_t id) = 0;   // slot 9
	virtual cIGZCursor *GetCursor() = 0;   // slot 8
	virtual bool SetCursor(uint32_t id) = 0;   // slot 11
	virtual bool SetCursor(cIGZCursor *cursor) = 0;   // slot 10
	virtual bool PushAutoCursor(uint32_t id) = 0;
	virtual bool PopAutoCursor() = 0;
	virtual void ShowCursor() = 0;
	virtual void HideCursor() = 0;
};

#endif
