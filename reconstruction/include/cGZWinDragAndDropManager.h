#ifndef SC4_CGZWINDRAGANDDROPMANAGER_H
#define SC4_CGZWINDRAGANDDROPMANAGER_H
// cGZWinDragAndDropManager: the drag and drop manager, a cGZWin (at +0x24) that is also a system service and a window message filter.
// Bases: the manager interface (+0), a message filter (+4), cRZSystemService (+8) and cGZWin (+0x24).
// Names of the class and its methods: the Mac build (names/mac64_pairs.tsv, work/gx/winmac.tsv); DetachFromParent and the fields are ours.

#include <list>
#include "cGZWin.h"
#include "cIGZWinDragAndDropManager.h"
#include "cIGZWinMessageFilter.h"
#include "cRZSystemService.h"

// the callback of EnumChildren: the last window below the cursor becomes the target
bool __cdecl SetDestWinForDragAndDropManager(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x009CC417

class cGZWinDragAndDropManager : public cIGZWinDragAndDropManager, public cIGZWinMessageFilter, public cRZSystemService, public cGZWin
{
public:
	cGZWinDragAndDropManager();   // 0x009CCF9C
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009CC235
	virtual uint32_t AddRef();   // 0x009CC225
	virtual uint32_t Release();   // 0x009CC22D
	virtual bool Init();   // 0x009CC4C8
	virtual bool Shutdown();   // 0x009CCB55
	virtual bool StartDrag(DragData *data, bool pending);   // 0x009CC905
	virtual bool CancelDrag();   // 0x009CCCAA
	virtual bool Drop();   // 0x009CCD10
	virtual bool IsDragging();   // 0x009CC287
	virtual DragData *GetDragData();   // 0x009CC29D
	virtual void SetDragData(DragData *data);   // 0x009CC5EF
	virtual void CreateDragData(DragData *out, uint32_t type, cRZVariant &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask);   // 0x009CC601
	virtual bool AddDropSourceProxyID(uint32_t id, cIGZWin *parent, bool add);   // 0x009CC2A4
	virtual bool AddDropSourceProxy(cIGZWin *win, bool add);   // 0x009CD0ED
	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg);   // 0x009CCB9F
	virtual bool GZPaint();   // 0x009CC669
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009CC30C
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009CC334
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009CC350
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);   // 0x009CC38A
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009CCD4F
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);   // 0x009CC2E1
	virtual ~cGZWinDragAndDropManager();   // 0x009CD0AA
	void DetachFromParent();   // 0x009CC3C4
	void SendMessage(cIGZWin *a, cIGZWin *b, uint32_t type, DragData *data, int32_t x, int32_t y);   // 0x009CC95C
	void SendMessage(cIGZWin *a, cIGZWin *b, cGZMessage &msg);   // 0x009CC7F4
	void StartCaptureSourceWindowImage();   // 0x009CC8AA
	void AddWindow();   // 0x009CC740
	void EndCaptureSourceWindowImage();   // 0x009CC999
	void ClearDragData();   // 0x009CC6F3

protected:
	bool initialized;          // +0xFC
	bool savedFlag;            // +0xFD
	uint8_t pad[2];
	DragData *dragData;       // +0x100
	std::list<cRZAutoRefCount<cIGZWin> > sources;       // +0x104
};

#endif
