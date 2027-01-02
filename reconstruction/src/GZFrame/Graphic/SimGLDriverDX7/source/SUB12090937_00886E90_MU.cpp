#include "DX7Driver.h"
namespace nSGLDX7 {
#pragma code_seg(".text$00886E90")
void cGDriver::MoveWindowRect(int x, int y)
{
	if (b252) {
		int w = windowRect.right - windowRect.left;
		int h = windowRect.bottom - windowRect.top;
		SetRect(&windowRect, x, y, x + w, y + h);
		viewportRect.right = w;
		viewportRect.bottom = h;
	}
}
#pragma code_seg()
}
