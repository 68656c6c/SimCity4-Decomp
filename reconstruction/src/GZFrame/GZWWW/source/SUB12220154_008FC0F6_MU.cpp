// flags: o1
// cGZWinHTML::Init: cursors, image factory, web system and the first document.
#include "cGZWinHTML.h"
#include "cIGZCOM.h"
#include "cIGZCursor.h"
#include "cIGZWWWSystem.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

cIGZCOM *GZCOM();   // 0x0090DDF1
typedef cRZSysServPtrGame<cIGZWWWSystem, 0x449b1912, 0x449b1939> cWWWSystemPtr;   // 0x008FA948, 0x008FA96D

#pragma code_seg(".text$008FC0F6")
bool cGZWinHTML::Init()
{
	if (IsInitialized()) return true;
	bool ok = cGZWin::Init();
	cIGZCursorManager *cursors = GetWindowManager()->GetCursorManager();
	linkCursor = cursors->GetCursor(0x12);
	if (!linkCursor) linkCursor = cursors->GetCursor(0x11);
	if (!linkCursor) linkCursor = cursors->GetCursor(1);
	if (linkCursor) linkCursor->AddRef();
	normalCursor = cursors->GetCursor(1);
	if (normalCursor) normalCursor->AddRef();
	{
		cRZString name("Missing.jpg");
		missingBitmapPath = name;
	}
	cIGZUnknown **factory = &imageFactory;
	if (!*factory) GZCOM()->GetClassObject(0xa2ffb5d3, 0x2ffbb60, reinterpret_cast<void **>(factory));
	SetCaption(cRZString("HTML Window"));
	cIGZWWWSystem **system = &webSystem;
	if (!*system) {
		*system = cWWWSystemPtr();
		if (*system) (*system)->AddRef();
		else GZCOM()->GetClassObject(0x849b190a, 0x449b1912, reinterpret_cast<void **>(system));
	}
	layout.window = this;
	layout.buffer = member68;
	SetHTMLPaintArea();
	cRZURL *url = &currentURL;
	if (url->GetFullURL().size() != 0 && SetURL(*url, false)) {
		layout.r1 = layout.r0;
		layout.r1.Offset(-layout.r0.left, -layout.r0.top);
	}
	return ok;
}

#pragma code_seg()
