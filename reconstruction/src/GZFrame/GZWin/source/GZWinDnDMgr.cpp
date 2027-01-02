// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cGZWinDragAndDropManager.h"
#include "cIGZMessageTarget.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)
typedef cRZSysServPtrGame<cIGZWinMgr, 0x000005A4, 0xA417445E> cWinMgrPtr;   // 0x004177C0, 0x004177F0
typedef cRZAutoRefCount<cIGZWin> cWinRef;
typedef cRZAutoRefCount<cIGZBuffer> cBufRef;
typedef std::list<cWinRef> cWinRefList;

#pragma code_seg(".text$009CC225")
uint32_t cGZWinDragAndDropManager::AddRef()
{
	return cRZSystemService::AddRef();
}

#pragma code_seg(".text$009CC22D")
uint32_t cGZWinDragAndDropManager::Release()
{
	return cRZSystemService::Release();
}

#pragma code_seg(".text$009CC235")
bool cGZWinDragAndDropManager::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x22BA0121:
		*outPtr = static_cast<cGZWin *>(this);
		break;
	case 0x287FB697:
		*outPtr = static_cast<cRZSystemService *>(this);
		break;
	case 0x4C0874D7:
		*outPtr = this;
		break;
	case 0xC6AE7085:
		*outPtr = static_cast<cIGZWinMessageFilter *>(this);
		break;
	default:
		return false;
	}
	AddRef();
	return true;
}

#pragma code_seg(".text$009CC287")
bool cGZWinDragAndDropManager::IsDragging()
{
	return dragData && dragData->type;
}

#pragma code_seg(".text$009CC29D")
cIGZWinDragAndDropManager::DragData *cGZWinDragAndDropManager::GetDragData()
{
	return dragData;
}

#pragma code_seg(".text$009CC2A4")
bool cGZWinDragAndDropManager::AddDropSourceProxyID(uint32_t id, cIGZWin *parent, bool add)
{
	if (parent || (parent = GetMainWindow()))
	{
		cIGZWin *win = parent->GetChildWindowFromIDRecursive(id);
		if (win)
			return AddDropSourceProxy(win, add);
	}
	return false;
}

#pragma code_seg(".text$009CC2E1")
bool cGZWinDragAndDropManager::GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture)
{
	if (newCapture != static_cast<cGZWin *>(this))
	{
		if (IsDragging())
			CancelDrag();
	}
	return true;
}

#pragma code_seg(".text$009CC30C")
bool cGZWinDragAndDropManager::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	if (key == 0x1B)
	{
		if (IsDragging())
			CancelDrag();
	}
	return true;
}

#pragma code_seg(".text$009CC334")
bool cGZWinDragAndDropManager::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsDragging())
		CancelDrag();
	return true;
}

#pragma code_seg(".text$009CC350")
bool cGZWinDragAndDropManager::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (IsDragging())
	{
		if (dragData->kind == 0xAC0C7F4A)
		{
			if (dragData->pending == false)
				Drop();
			else
				CancelDrag();
		}
	}
	return true;
}

#pragma code_seg(".text$009CC38A")
bool cGZWinDragAndDropManager::GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags)
{
	if (IsDragging())
	{
		if (dragData->kind == 0x0C0C7F51)
		{
			if (dragData->pending == false)
				Drop();
			else
				CancelDrag();
		}
	}
	return true;
}

#pragma code_seg(".text$009CC3C4")
void cGZWinDragAndDropManager::DetachFromParent()
{
	if (parent)
	{
		parent->ChildRemove(static_cast<cGZWin *>(this));
		parent = 0;
	}
}

#pragma code_seg(".text$009CC3DD")
cIGZWinDragAndDropManager::DragData::DragData()
	: type(0), startX(0), startY(0), curX(0), curY(0), imageSel(0), pending(false), kind(0xAC0C7F4A)
{
}

#pragma code_seg(".text$009CC53A")
cIGZWinDragAndDropManager::DragData::~DragData()
{
}

#pragma code_seg(".text$009CC576")
cIGZWinDragAndDropManager::DragData &cIGZWinDragAndDropManager::DragData::operator=(const DragData &other)
{
	type = other.type;
	variant = other.variant;
	source = other.source;
	startX = other.startX;
	startY = other.startY;
	target = other.target;
	curX = other.curX;
	curY = other.curY;
	image = other.image;
	mask = other.mask;
	imageSel = other.imageSel;
	pending = other.pending;
	kind = other.kind;
	return *this;
}

#pragma code_seg(".text$009CC5EF")
void cGZWinDragAndDropManager::SetDragData(DragData *data)
{
	if (dragData)
		*dragData = *data;
}

#pragma code_seg(".text$009CC601")
void cGZWinDragAndDropManager::CreateDragData(DragData *out, uint32_t type, cRZVariant &value, cIGZWin *source, uint32_t kind, int32_t x, int32_t y, cIGZBuffer *image, cIGZBuffer *mask)
{
	out->type = type;
	out->variant = value;
	out->source = source;
	out->kind = kind;
	out->startX = x;
	out->startY = y;
	out->target = 0;
	out->curX = 0;
	out->curY = 0;
	out->image = image;
	out->mask = mask;
	out->imageSel = 0;
	out->pending = false;
}

#pragma code_seg(".text$009CC669")
bool cGZWinDragAndDropManager::GZPaint()
{
	if (IsDragging())
	{
		cBufRef *r = (dragData->imageSel == 1) ? &dragData->mask : &dragData->image;
		cIGZBuffer *img = r->p;
		if (img)
		{
			cRZRect src = *img->GetBufferArea();
			cRZRect dst;
			dst.left = rect24.left;
			dst.top = rect24.top;
			dst.right = rect24.left - src.left + src.right;
			dst.bottom = rect24.top - src.top + src.bottom;
			member6C->Blt(img, src, dst);
		}
	}
	else
		DetachFromParent();
	return true;
}

#pragma code_seg(".text$009CC6F3")
void cGZWinDragAndDropManager::ClearDragData()
{
	dragData->type = 0;
	dragData->source = 0;
	dragData->target = 0;
	dragData->image = 0;
	dragData->mask = 0;
}


#pragma code_seg(".text$009CC417")
bool __cdecl SetDestWinForDragAndDropManager(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	cIGZWinDragAndDropManager *mgr = (cIGZWinDragAndDropManager *)context;
	cIGZWinDragAndDropManager::DragData *dd = mgr->GetDragData();
	cIGZWin *src = dd->source.p;
	cIGZWin *child = (cIGZWin *)object;
	int32_t x, z;
	child->GetWindowManager()->GetCursorScreenPosition(x, z);
	if (child != src && child != (cIGZWin *)((char *)mgr + 0x24) && child->GetFlag(1) && child->GetFlag(0x8000) && !child->GetFlag(0x200000) && child->IsPointInWindowScreenCoordinates(x, z))
	{
		dd->target = child;
		child->EnumChildren(0x22BA0121, SetDestWinForDragAndDropManager, mgr);
	}
	return true;
}

#pragma code_seg(".text$009CC4C8")
bool cGZWinDragAndDropManager::Init()
{
	if (!initialized)
	{
		initialized = true;
		if (!dragData)
			dragData = new DragData;
	}
	SetFlag(0x40000, true);
	SetFlag(0x20000, true);
	SetFlag(4, true);
	return cGZWin::Init();
}

#pragma code_seg(".text$009CC740")
void cGZWinDragAndDropManager::AddWindow()
{
	if (dragData)
	{
		cIGZWin *main = GetMainWindow();
		if (main && !main->ChildExists(static_cast<cGZWin *>(this)))
		{
			int32_t x = dragData->startX;
			int32_t y = dragData->startY;
			dragData->source.p->WindowToWindowCoordinates(main, x, y);
			GZWinMoveTo(x, y);
			int32_t w = 16, h = 16;
			cIGZBuffer *img = dragData->image.p;
			if (img)
			{
				w = img->Width();
				h = dragData->image.p->Height();
			}
			SetSize(w, h);
			main->ChildAdd(static_cast<cGZWin *>(this));
		}
	}
}

#pragma code_seg(".text$009CC7F4")
void cGZWinDragAndDropManager::SendMessage(cIGZWin *a, cIGZWin *b, cGZMessage &msg)
{
	cRZAutoRefCount<cIGZMessageTarget> target;
	cWinMgrPtr svc;
	if (svc)
	{
		if (a && svc->IsWindowValid(a))
		{
			if (a->QueryInterface(0xE98B2F57, target.AsPPVoid()))
				target->DoMessage(msg);
		}
		if (b && svc->IsWindowValid(b))
		{
			if (b->QueryInterface(0xE98B2F57, target.AsPPVoid()))
				target->DoMessage(msg);
		}
	}
}

#pragma code_seg(".text$009CC8AA")
void cGZWinDragAndDropManager::StartCaptureSourceWindowImage()
{
	savedFlag = dragData->source.p->GetFlag(0x10000);
	dragData->source.p->SetFlag(0x10000, true);
}

#pragma code_seg(".text$009CC905")
bool cGZWinDragAndDropManager::StartDrag(DragData *data, bool pending)
{
	if (initialized)
	{
		if (IsDragging())
			CancelDrag();
		if (data && data->type)
		{
			*dragData = *data;
			dragData->pending = pending;
			if (!pending)
				AddWindow();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CC95C")
void cGZWinDragAndDropManager::SendMessage(cIGZWin *a, cIGZWin *b, uint32_t type, DragData *data, int32_t x, int32_t y)
{
	if (a || b)
	{
		cGZMessage msg;
		msg.type = type;
		msg.data1 = (uint32_t)data;
		msg.data2 = x;
		msg.data3 = y;
		SendMessage(a, b, msg);
	}
}

#pragma code_seg(".text$009CCB55")
bool cGZWinDragAndDropManager::Shutdown()
{
	if (initialized)
	{
		initialized = false;
		if (dragData)
		{
			delete dragData;
			dragData = 0;
		}
		sources.clear();
		return cGZWin::Shutdown();
	}
	return false;
}

#pragma code_seg(".text$009CCB9F")
bool cGZWinDragAndDropManager::DoMessage(cIGZWin *win, cGZMessage &msg)
{
	cWinRef ref(win);
	cWinRefList::iterator it;
	it = std::find(sources.begin(), sources.end(), ref);
	if (it != sources.end())
	{
		switch (msg.type)
		{
		case 5:
			if (IsDragging())
				CancelDrag();
			break;
		case 7:
		{
			DragData d;
			CreateDragData(&d, 0xCC0CAE33, cRZVariant(win), win, 0xAC0C7F4A, msg.data1, msg.data2, 0, 0);
			StartDrag(&d, true);
			break;
		}
		case 10:
			CancelDrag();
			break;
		case 13:
			if (IsDragging())
				GZSetCapture();
			break;
		}
	}
	return false;
}

#pragma code_seg(".text$009CCCAA")
bool cGZWinDragAndDropManager::CancelDrag()
{
	if (initialized)
	{
		if (IsDragging())
		{
			if (dragData)
			{
				if (!dragData->pending)
					SendMessage(dragData->target.p, dragData->source.p, 0x8C0A1FCC, dragData, dragData->curX, dragData->curY);
				ClearDragData();
			}
		}
		if (GZAmCapturing())
			GZReleaseCapture();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CCD10")
bool cGZWinDragAndDropManager::Drop()
{
	if (initialized)
	{
		if (dragData)
		{
			SendMessage(dragData->target.p, dragData->source.p, 0x8C085F48, dragData, dragData->curX, dragData->curY);
			ClearDragData();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CCD4F")
bool cGZWinDragAndDropManager::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (IsDragging())
	{
		if (dragData->pending)
		{
			if (dragData->source.p)
			{
				int32_t lx = x, lz = z;
				WindowToWindowCoordinates(dragData->source.p, lx, lz);
				if (abs(x - lx) > 3 || abs(z - lz) > 3)
				{
					dragData->pending = false;
					SendMessage(dragData->target.p, dragData->source.p, 0xAC0FE76D, dragData, dragData->curX, dragData->curY);
					StartCaptureSourceWindowImage();
					AddWindow();
					SetFocus();
					return true;
				}
			}
			else
				dragData->pending = false;
		}
		if (!dragData->pending)
		{
			EndCaptureSourceWindowImage();
			int32_t dx = x - dragData->startX;
			int32_t dz = z - dragData->startY;
			if (dx || dz)
				GZWinOffset(dx, dz);
			dragData->curX = x;
			dragData->curY = z;
			cIGZWin *old = dragData->target;
			dragData->target = 0;
			cIGZWin *p = dragData->source.p->GetParentWin();
			while (dragData->target.p == 0 && p)
			{
				p->EnumChildren(0x22BA0121, SetDestWinForDragAndDropManager, (cIGZWinDragAndDropManager *)this);
				p = p->GetParentWin();
			}
			if (old && old != dragData->target.p)
				SendMessage(old, dragData->source.p, 0x6C085F45, dragData, dragData->curX, dragData->curY);
			if (old != dragData->target.p && dragData->target.p)
				SendMessage(dragData->target.p, dragData->source.p, 0xAC085F43, dragData, dragData->curX, dragData->curY);
			if (dragData->source.p)
				SendMessage(dragData->target.p, dragData->source.p, 0xAC085F47, dragData, dragData->curX, dragData->curY);
		}
	}
	else
		CancelDrag();
	return true;
}

#pragma code_seg(".text$009CCF9C")
cGZWinDragAndDropManager::cGZWinDragAndDropManager() : cRZSystemService(0x0C0874C6, 0x1312CF, 0x1312CF), initialized(false), savedFlag(false), dragData(0)
{
}

#pragma code_seg(".text$009CD0AA")
cGZWinDragAndDropManager::~cGZWinDragAndDropManager()
{
}

#pragma code_seg(".text$009CD0ED")
bool cGZWinDragAndDropManager::AddDropSourceProxy(cIGZWin *win, bool add)
{
	cWinRef ref(win);
	cWinRefList::iterator it;
	it = std::find(sources.begin(), sources.end(), ref);
	if (add)
	{
		if (it == sources.end())
		{
			win->AddMessageFilter(static_cast<cIGZWinMessageFilter *>(this));
			sources.push_back(ref);
			return false;
		}
	}
	else if (it != sources.end())
	{
		(*it).p->RemoveMessageFilter(static_cast<cIGZWinMessageFilter *>(this));
		sources.erase(it);
	}
	return true;
}

#pragma code_seg()
