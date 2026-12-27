// Software rasterizer: window-owning GDI driver, copies the changed cells to the window (names inferred).
#include "cRZAutoRefCount.h"
#include <vector>
#include <algorithm>
typedef unsigned char u8_008E18E0;
typedef unsigned int u32_008E18E0;
typedef int i32_008E18E0;

struct sRect77_008E18E0 { i32_008E18E0 l, t, r, b; };
// The DIB back buffer interface (see f33_dib.cpp); only the slots used here.
class cBackBufIf77_008E18E0
{
public:
	virtual bool QueryInterface(u32_008E18E0 iid, void **ppv) = 0;
	virtual u32_008E18E0 AddRef() = 0;
	virtual u32_008E18E0 Release() = 0;
	virtual bool Init() = 0;
	virtual void Shutdown() = 0;
	virtual void Reset() = 0;
	virtual bool v6_008E18E0() = 0;
	virtual int v7_008E18E0() = 0;
	virtual void v8_008E18E0(int, void *) = 0;
	virtual int v9_008E18E0() = 0;
	virtual int Open(void *hwnd, int w, int h, int unused, u8_008E18E0 fullscreen) = 0;
	virtual void Close() = 0;
	virtual bool IsOpen() = 0;
	virtual bool v13() = 0;
	virtual int v14() = 0;
	virtual bool Lock(void *out) = 0;
	virtual void v16_008E18E0() = 0;
	virtual int v17_008E18E0() = 0;
	virtual void v18_008E18E0(int a) = 0;
	virtual bool Realize_008E18E0(bool a) = 0;
	virtual bool v20_008E18E0() = 0;
	virtual bool Draw(int x, int y, int cw, int ch) = 0;
	virtual bool DrawAll_008E18E0() = 0;
};

class cWinDrv77_008E18E0
{
public:
	char pad0[0x354];
	i32_008E18E0 maxW, maxH;         // +0x354
	char pad0b[0x384 - 0x35c];
	cRZAutoRefCount<cBackBufIf77_008E18E0> device;   // +0x384 (the window procedure 0x008E1A70 assigns it with 0x0054DB10)
	u8_008E18E0 flag388, flag389;
	u8_008E18E0 pad2[2];
	void *hwnd;             // +0x38c
	u8_008E18E0 pad3[0x398 - 0x390];
	u8_008E18E0 flag398;
	u8_008E18E0 pad3b[0x3b4 - 0x399];
	u32_008E18E0 w, h, bpp;          // +0x3b4
	u8_008E18E0 pad4[0x3d0 - 0x3c0];
	u8_008E18E0 fullscreen;         // +0x3d0
	void ClearBuffers_008E18E0();    // 0x008E1570
	void Present(i32_008E18E0 x, i32_008E18E0 y, i32_008E18E0 w, i32_008E18E0 h, bool useList);   // 0x008E18E0
	u8_008E18E0 pad5[0x3f8 - 0x3d1 - 4];
	u32_008E18E0 pad5b;
	std::vector<std::vector<int> > bufs;   // +0x3f8
	std::vector<u8_008E18E0> list;                  // +0x404
};

#pragma code_seg(".text$008E18E0")
void cWinDrv77_008E18E0::Present(i32_008E18E0 x, i32_008E18E0 y, i32_008E18E0 w, i32_008E18E0 h, bool useList)
{
	if (w && h)
	{
		if (device->IsOpen())
		{
			if (useList && !device->v13())
			{
				const u8_008E18E0 *p = &list[0];
				const u8_008E18E0 *e = p + list.size();
				for (; p != e; p++)
				{
					sRect77_008E18E0 r;
					int row = *p++;
					r.t = row << 4;
					r.b = std::min(r.t + 0x10, maxH);
					while (*p != 0xff)
					{
						int firstColumn = *p++;
						int endColumn = *p++;
						r.l = firstColumn << 4;
						r.r = std::min(endColumn << 4, maxW);
						if (!device->Draw(r.l, r.t, r.r - r.l, r.b - r.t))
						{
							ClearBuffers_008E18E0();
							break;
						}
					}
				}
			}
			else
			{
				if (!device->Draw(x, y, w, h))
					ClearBuffers_008E18E0();
			}
			if (device->v13())
			{
				int n = device->v14();
				for (int i = 0; i < n - 1; i++)
					bufs[i].swap(bufs[i + 1]);
			}
		}
	}
}
#pragma code_seg()

// needs-merge-with: src/game/cWinDrv77_008E18E0/SWWinDrv77.cpp
// needs-merge-with: src/game/cWinDrv77_008E18E0/SWWinDrv77.cpp
// submitted: noratheexplora; model Claude Opus 5.6
