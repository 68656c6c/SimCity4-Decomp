#ifndef SC4_CIGZWINDRAGANDDROPMANAGER_H
#define SC4_CIGZWINDRAGANDDROPMANAGER_H
// cIGZWinDragAndDropManager (IID 0x4C0874D7): the drag and drop manager of the windows. Name, DragData and most method names: the Mac build
// (names/mac64_pairs.tsv, work/gx/winmac.tsv).

#include "gzcom.h"
#include "cIGZBuffer.h"
#include "cIGZWin.h"
#include "cRZAutoRefCount.h"
#include "cRZVariant.h"

// called and not expanded here: 0x0054DB10, one body for both types
template <> cRZAutoRefCount<cIGZWin> &cRZAutoRefCount<cIGZWin>::operator=(const cRZAutoRefCount<cIGZWin> &other);
template <> cRZAutoRefCount<cIGZBuffer> &cRZAutoRefCount<cIGZBuffer>::operator=(const cRZAutoRefCount<cIGZBuffer> &other);

class cIGZWinDragAndDropManager : public cIGZUnknown
{
public:
	// the state of a drag, 0x44 bytes; the names of the fields are ours
	struct DragData
	{
		DragData();   // 0x009CC3DD
		~DragData();   // 0x009CC53A
		DragData &operator=(const DragData &other);   // 0x009CC576
		uint32_t type;        // +0x00
		cRZVariant variant;      // +0x04
		cRZAutoRefCount<cIGZWin> source;       // +0x18
		int32_t startX;       // +0x1C
		int32_t startY;       // +0x20
		cRZAutoRefCount<cIGZWin> target;       // +0x24
		int32_t curX;         // +0x28
		int32_t curY;         // +0x2C
		cRZAutoRefCount<cIGZBuffer> image;        // +0x30
		cRZAutoRefCount<cIGZBuffer> mask;         // +0x34
		int32_t imageSel;     // +0x38
		bool pending;         // +0x3C
		uint32_t kind;        // +0x40
	};

	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool StartDrag(DragData *data, bool pending) = 0;   // 5
	virtual bool CancelDrag() = 0;   // 6
	virtual bool Drop() = 0;   // 7
	virtual bool IsDragging() = 0;   // 8
	virtual DragData *GetDragData() = 0;   // 9
	virtual void SetDragData(DragData *data) = 0;   // 10
	virtual void CreateDragData(DragData *out, uint32_t type, cRZVariant &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask) = 0;   // 11
	virtual bool AddDropSourceProxyID(uint32_t id, cIGZWin *parent, bool add) = 0;   // 12
	virtual bool AddDropSourceProxy(cIGZWin *win, bool add) = 0;   // 13
};

#endif
