// flags: o1
// cGZClipboardManager window procedure (cWin78 in dec/f78_clip.cpp).
#include <string.h>
#include <string>
#include "gzcom.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "cRZString.h"

class cWinOwner89
{
public:
	virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
	virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
	virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
	virtual void s15(); virtual void s16(); virtual void s17();
	virtual void s18();
	virtual void OnText(cRZString *text, int flag);   // slot 19 (+0x4c)
};

class cWin89
{
public:
	bool enabled;      // +0
	uint32_t busy;     // +4
	uint32_t f8;       // +8
	cWinOwner89 *owner;   // +0xC
	void *hwnd;        // +0x10
	void *nextViewer;  // +0x14
	uint32_t lang;     // +0x18
	bool GetText(cRZString *out);   // 0x00923444
};

#pragma code_seg(".text$00923A0F")
long __stdcall ClipWndProc89(HWND h, UINT msg, WPARAM w, LPARAM l)
{
	cWin89 *win = (cWin89 *)GetWindowLongA(h, GWL_USERDATA);
	if (win && win->enabled)
	{
		if (msg == WM_CHANGECBCHAIN)
		{
			if ((HWND)w == win->nextViewer)
				win->nextViewer = (void *)l;
			else if (win->nextViewer)
				SendMessageA((HWND)win->nextViewer, msg, w, l);
			return 0;
		}
		if (msg == WM_DRAWCLIPBOARD)
		{
			cRZString text;
			if (win->owner && win->GetText(&text))
			{
				win->busy++;
				win->owner->OnText(&text, 1);
				win->busy--;
			}
			if (win->nextViewer)
				SendMessageA((HWND)win->nextViewer, msg, w, l);
			return 0;
		}
	}
	return DefWindowProcA(h, msg, w, l);
}
#pragma code_seg()
