// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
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

// (the value slots used here; each type has GetVal(), GetVal(&) and SetVal)
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
	virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
	virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void SetValUint8(uint8_t value) = 0;     // slot 14
	virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
	virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual void Slot24() = 0; virtual void Slot25() = 0;
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual void Slot27() = 0; virtual void Slot28() = 0;
	virtual void SetValSint32(int32_t value) = 0;    // slot 29
};

class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
	virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
	virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
	virtual void Slot12(); virtual void Slot13();
	virtual void SetValUint8(uint8_t value);
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
	virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
	virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
	virtual void Slot24(); virtual void Slot25();
	virtual void SetValUint32(uint32_t value);
	virtual void Slot27(); virtual void Slot28();
	virtual void SetValSint32(int32_t value);
private:
	uint8_t data[0x14 - 4];
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

bool InvalidateChildCallback_0099E62D(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x0099B9AC

// (cRZSysServPtr, under a name of its own as elsewhere: these calls go to the
// game-code copies of its constructors and of its destructor, 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

#pragma code_seg()


// a filter reference taken by copy (the out-of-line copy constructor AddRefs)
struct cGZWinFilterRef_0099E62D
{
	cGZWinFilterRef_0099E62D(const cRZAutoRefCount<cIGZWinMessageFilter> &other);   // 0x00966956
	~cGZWinFilterRef_0099E62D()
	{
		if (p)
			p->Release();
	}
	cIGZWinMessageFilter *p;
};

#pragma code_seg(".text$0099E62D")
bool cGZWin::PlotComposite()
{
	bool visible = (flags >> 5) & 1;
	bool needsPlot = flags & 1;
	if (visible)
	{
		if (!needsPlot && !SurfaceNeedsUpdate())
			return false;
		FadeStep();
	}
	else if (!needsPlot)
		return false;

	cGZMessage msg;
	msg.data1 = 0;
	msg.data2 = 0;
	msg.data3 = 0;
	msg.type = 0x16;
	bool wasIterating = iteratingFilters;
	iteratingFilters = true;
	FilterList::iterator it = filters.begin();
	bool handled = false;
	for (; !handled && it != filters.end(); ++it)
		handled |= (*it)->DoMessage(this, msg);
	iteratingFilters = wasIterating;
	if (!wasIterating)
	{
		for (FilterList::iterator pending = pendingFilters.begin(); pending != pendingFilters.end(); ++pending)
		{
			cGZWinFilterRef_0099E62D ref(*pending);
			FilterList::iterator found = std::find(filters.begin(), filters.end(), ref.p);
			if (pending != filters.end())
				filters.erase(found);
		}
		pendingFilters.clear();
	}
	if (handled)
		return true;

	if (dirty)
	{
		if (surface)
		{
			if (parent)
				dirty = false;
			if ((flags & 0x20000) && (flags & 0x40000))
				RefreshSurface();
		}
		{
			cRZAutoRefCount<cIGZDrawContext> draw(member6C);
			if (draw)
			{
				draw->PushTransform();
				draw->OffsetAbsolute(rect34.TopLeft());
				draw->ClipAbsolute(rect34);
				draw->ClipReset();
				draw->GetTransformStackDepth();
				draw->PushState();
				draw->ResetToDefaultState();
				bool shaded = GetFlag(4) && !GetFlag(0x10000);
				draw->SetAlphaBlend(shaded);
				draw->SetBltModulate(shaded);
				if (GetFlag(8) && !GetFlag(0x10000))
					draw->SetColor(shadeColor);
				else
					draw->SetColor(0xFFFFFFFF);
				draw->Resume();
			}
			GZPaint();
			if (surface)
				flags |= 0x400000;
			if (draw)
			{
				draw->Suspend();
				draw->PopState();
				draw->PopTransform();
			}
		}
		cGZWinChildList *list = childList;
		list->lockCount++;
		std::list<cIGZWin *>::reverse_iterator child = list->children.rbegin();
		std::list<cIGZWin *>::reverse_iterator end = list->children.rend();
		if (GetFlag(0x8000000))
		{
			for (; child != end; ++child)
			{
				cIGZWin *win = *child;
				win->SetFlag(0x4000000, true);
				winMgr->AppendToPlotStrategy(win);
			}
		}
		else
		{
			std::vector<cRZRect> plotted;
			for (; child != end; ++child)
			{
				cIGZWin *win = *child;
				if (!win->IsVisible())
					continue;
				if (win->GetFlag(0x8000000))
				{
					win->SetFlag(0x4000000, true);
					winMgr->AppendToPlotStrategy(win);
					plotted.push_back(*win->GetAreaAbsolute());
				}
				else
				{
					bool overlaps = false;
					cRZRect area;
					if (!plotted.empty())
					{
						area = *win->GetAreaAbsolute();
						uint32_t i = 0;
						uint32_t count = plotted.size();
						for (; i < count; i++)
						{
							if (area.Intersects(&plotted[i]))
							{
								plotted.push_back(area);
								overlaps = true;
								break;
							}
						}
					}
					if (!overlaps)
						win->Plot();
					else
					{
						win->SetFlag(0x4000000, true);
						winMgr->AppendToPlotStrategy(win);
					}
				}
			}
		}
		UnlockChildren(list);
	}
	else
		EnumChildren(0x22BA0121, InvalidateChildCallback_0099E62D, winMgr);
	return true;
}
#pragma code_seg()

// submitted: alfrothull; model claude-opus-5-6
