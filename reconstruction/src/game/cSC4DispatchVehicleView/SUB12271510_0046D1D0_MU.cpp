// cSC4DispatchVehicleView_0046D1D0: collects the rectangles that cover the view, the main window first.
#include <list>
#include "gzcom.h"

struct cRZRect
{
	int left, top, right, bottom;
	cRZRect() {}
	cRZRect(const cRZRect &o) : left(o.left), top(o.top), right(o.right), bottom(o.bottom) {}
	int Width() const { return right - left; }
	int Height() const { return bottom - top; }
};

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)() = 0;
#define V2 V1 V1
#define V4 V2 V2
#define V8 V4 V4
#define V16 V8 V8
class cIGZWin;
typedef bool (__cdecl *WindowCallback)(cIGZWin *parent, uint32_t id, cIGZWin *window, void *context);
class cIGZWin : public cIGZUnknown
{
public:
	V16 V8 V4 V1
	virtual void EnumChildren(uint32_t id, WindowCallback callback, void *context) = 0;   // +0x80
	V16 V1
	virtual const cRZRect *GetAreaAbsolute() = 0;                          // +0xc8
};

struct cCoverRect_0046D1D0
{
	cRZRect area;
	unsigned char alpha;
	// codegen-only: written out as an assignment, as in the merged sibling 0x0046C3C0; the implicit copy
	// constructor leaves 6 lines different here too.
	cCoverRect_0046D1D0() {}
	cCoverRect_0046D1D0(const cCoverRect_0046D1D0 &o) { *this = o; }
};
extern cIGZWin *DAT_00b43dc8_0046D1D0;
bool __cdecl sEnumChildWindows_0046D1D0(cIGZWin *parent, uint32_t id, cIGZWin *window, void *context);   // 0x0046C3C0

class cSC4DispatchVehicleView_0046D1D0
{
public:
	void BuildWindowClipList();
private:
	char pad_0x00[0x9c];
	std::list<cCoverRect_0046D1D0> coverRects;   // +0x9c
};
#pragma code_seg(".text$0046D1D0")
void cSC4DispatchVehicleView_0046D1D0::BuildWindowClipList()
{
	cIGZWin *mainWindow = DAT_00b43dc8_0046D1D0;
	if (mainWindow)
	{
		coverRects.clear();
		// read into a local first, as in 0x0046C3C0
		cRZRect area = *mainWindow->GetAreaAbsolute();
		cCoverRect_0046D1D0 cover;
		cover.area = area;
		cover.alpha = 0xff;
		coverRects.push_back(cover);
		mainWindow->EnumChildren(0x22ba0121, sEnumChildWindows_0046D1D0, this);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
