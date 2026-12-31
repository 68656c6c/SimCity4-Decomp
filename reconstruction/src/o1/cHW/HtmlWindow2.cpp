// flags: o1
// cGZWinHTML: Shutdown and the mouse wheel.
#include "cGZWinHTML.h"
#include "cHTMLDocument.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZWWWSystem.h"
#include "cIGZWinScrollbar.h"

template <class T>
__forceinline void ReleaseAndClear(T *&p)
{
	if (p)
	{
		p->Release();
		p = 0;
	}
}

#pragma code_seg(".text$008FA329")
bool cGZWinHTML::Shutdown()
{
	if (IsInitialized())
	{
		CancelCurrentLoadRequest();
		cRZCallbackTimer *timer = &refreshTimer;
		timer->Stop();
		ReleaseAndClear(imageFactory);
		ReleaseAndClear(webSystem);
		ReleaseAndClear(linkCursor);
		ReleaseAndClear(normalCursor);
		ReleaseAndClear(document);
		ReleaseAndClear(verticalBar);
		ReleaseAndClear(horizontalBar);
		ReleaseAndClear(verticalBarImage);
		ReleaseAndClear(horizontalBarImage);
		return cGZWin::Shutdown();
	}
	return true;
}

#pragma code_seg(".text$008FA4EE")
bool cGZWinHTML::GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta)
{
	if (!IsMouseCaptured())
	{
		int32_t newFlags = htmlFlags | kKeyboardScroll;
		if (delta > 0)
		{
			for (int n = delta / 100; n > 0; n--)
				GZOnKeyDown(0x26, 0);
		}
		else if (delta < 0)
		{
			for (int n = delta / -100; n > 0; n--)
				GZOnKeyDown(0x28, 0);
		}
		htmlFlags = newFlags;
	}
	return true;
}
#pragma code_seg()
