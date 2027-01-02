#include "DX7Driver.h"

namespace nSGLDX7
{
static const char *gWindowClassName = "GDriverClass--DirectX";   // 0x00B12288
static const char *gWindowTitle = "GDriverWindow--DirectX";   // 0x00B1228C

#pragma code_seg(".text$00888F50")
void cGDriver::SetVideoMode(int32_t index, void *window, bool show, bool b)
{
	EndSceneInl();
	if (index == -1)
	{
		if (mode.index != -1 && unknown10C != 0)
		{
			ReleaseDeviceResources();
			DestroyWindow((HWND)unknown10C);
			unknown10C = 0;
			mode.index = (uint32_t)-1;
		}
		return;
	}
	b253 = b;
	HINSTANCE instance = GetModuleHandleA(NULL);
	if (index >= (int32_t)modeCount)
	{
		lastError = 2;
		return;
	}
	if (mode.index != (uint32_t)-1)
		SetVideoMode(-1, 0, false, false);
	prevProc = window ? (WNDPROC)window : DefWindowProcA;
	GetVideoModeInfo((uint32_t)index, mode);
	// the reset is written out in both branches; the compiler merges the tails
	if (mode.isFullscreen)
	{
		b252 = false;
		unknown10C = (uint32_t)CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0, 0, mode.width, mode.height, NULL, NULL, instance, NULL);
		SetWindowLongA((HWND)unknown10C, GWL_USERDATA, (LONG)this);
		SetWindowPos((HWND)unknown10C, NULL, 0, 0, mode.width, mode.height, SWP_NOMOVE | SWP_NOZORDER);
		if (!ResetDevice())
		{
			ReleaseDeviceResources();
			DestroyWindow((HWND)unknown10C);
			unknown10C = 0;
		}
	}
	else
	{
		b252 = true;
		RECT rc;
		rc.left = 0;
		rc.top = 0;
		rc.right = mode.width;
		rc.bottom = mode.height;
		AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW | WS_VISIBLE, FALSE);
		unknown10C = (uint32_t)CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, 0, 0, NULL, NULL, instance, NULL);
		SetWindowLongA((HWND)unknown10C, GWL_USERDATA, (LONG)this);
		SetWindowPos((HWND)unknown10C, NULL, 0, 0, rc.right - rc.left, rc.bottom - rc.top, SWP_NOMOVE | SWP_NOZORDER);
		if (!ResetDevice())
		{
			ReleaseDeviceResources();
			DestroyWindow((HWND)unknown10C);
			unknown10C = 0;
		}
	}
	if (unknown10C == 0)
	{
		lastError = 6;
		mode.index = (uint32_t)-1;
		return;
	}
	if (show)
	{
		ShowWindow((HWND)unknown10C, SW_SHOW);
		UpdateWindow((HWND)unknown10C);
	}
}
}  // namespace nSGLDX7
#pragma code_seg()
