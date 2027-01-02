// Renderer self-test (names inferred): draws an 8x8 grid of small white quads
// for 20 frames, snapshots a 64x64 block of the frame buffer on the last one
// and samples it on an 8-pixel lattice; the driver passes when more than one
// lattice point came out lit. The driver is a cIGZGDriver (slot names as in
// reconstruction/include/GLDriver.h).
#include <vector>
#include "gzcom.h"
#include "cIGZBuffer.h"
#include "cIGZFramework.h"
#include "cIGZGDriver.h"

// interface ID 0xE69BFE2A (this driver's version returns the image)
class cIGZGSnapshotExtension : public cIGZUnknown
{
public:
	virtual cIGZBuffer *CopyColorBuffer(int32_t x, int32_t y, int32_t width, int32_t height, cIGZBuffer *reuse) = 0;
};

// the service whose slot 12 is called around the test
class cIGZGfxSvc_008D2320 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_008D2320() = 0;
	virtual void vfn_0x10_008D2320() = 0;
	virtual void vfn_0x14_008D2320() = 0;
	virtual void vfn_0x18_008D2320() = 0;
	virtual void vfn_0x1c_008D2320() = 0;
	virtual void vfn_0x20_008D2320() = 0;
	virtual void vfn_0x24_008D2320() = 0;
	virtual void vfn_0x28_008D2320() = 0;
	virtual void vfn_0x2c_008D2320() = 0;
	virtual void vfn_0x30() = 0;   // slot 12
};

cIGZFramework *RZGetFramework();   // 0x008793EC

// (a service pointer whose constructor is expanded inline here; destructor 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cGfxServPtr_008D2320
{
public:
	cGfxServPtr_008D2320() : srv(0)
	{
		cIGZFramework *fw = RZGetFramework();
		if (fw)
			fw->GetSystemService(srvid, iid, (void **)&srv);
	}
	~cGfxServPtr_008D2320();
	T *operator->() const { return srv; }
	operator T *() const { return srv; }
protected:
	T *srv;
};

struct sTestVertex_008D2320
{
	float x, y, z;
	uint8_t r, g, b, a;
};

struct sLitPoint_008D2320
{
	int32_t x, y;
	float brightness;
};

#pragma code_seg(".text$008D2320")
bool TestRenderer_008D2320(cIGZGDriver *driver)
{
	sGDMode mode;
	driver->GetVideoModeInfo(mode);
	if (!mode.isHardware)
		return false;
	bool passed = false;
	driver->GetError();
	cGfxServPtr_008D2320<cIGZGfxSvc_008D2320, 0x0073283C, 0xC416025C> svcA;
	cGfxServPtr_008D2320<cIGZGfxSvc_008D2320, 0xC47B747C, 0xC416025C> svcB;
	svcB->vfn_0x30();
	sTestVertex_008D2320 verts[256] = {0};
	cIGZBuffer *image = 0;
	driver->ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	for (int frame = 0; frame < 20; frame++)
	{
		sTestVertex_008D2320 *v = verts;
		for (int row = 0; row < 8; row++)
		{
			for (int col = 0; col < 8; col++)
			{
				float top = (float)row * 8.125f + 4.0f - 0.0625f;
				float bottom = 0.125f + top;
				float left = (float)col * 8.125f + 4.0f - 0.0625f;
				float right = 0.125f + left;
				v[0].x = left;
				v[0].y = top;
				v[1].x = left;
				v[1].y = bottom;
				v[2].x = right;
				v[2].y = bottom;
				v[3].x = right;
				v[3].y = top;
				for (int k = 0; k < 4; k++)
				{
					v[k].r = 0xFF;
					v[k].g = 0xFF;
					v[k].b = 0xFF;
					v[k].a = 0xFF;
				}
				v += 4;
			}
		}
		driver->Clear(0x4000);
		driver->Disable(4);
		driver->Disable(3);
		driver->Disable(0);
		driver->Disable(1);
		driver->Disable(5);
		driver->InterleavedArrays(1, sizeof(sTestVertex_008D2320), verts);
		driver->DrawArrays(6, 0, 256);
		if (frame == 19)
		{
			cIGZGSnapshotExtension *snap = 0;
			driver->QueryInterface(0xE69BFE2A, (void **)&snap);
			image = snap->CopyColorBuffer(0, 0, 64, 64, 0);
			if (snap)
				snap->Release();
		}
		driver->Flush();
	}
	driver->Clear(0x4000);
	driver->Flush();
	svcB->vfn_0x30();
	if (image)
	{
		std::vector<sLitPoint_008D2320> lit;
		for (int y = 0; y < 8; y++)
		{
			for (int x = 0; x < 8; x++)
			{
				uint32_t pixel = image->GetPixel(4 + x * 8, 4 + y * 8);
				uint32_t sum = ((pixel >> 16) & 0xFF) + ((pixel >> 8) & 0xFF) + (pixel & 0xFF);
				if (sum)
				{
					sLitPoint_008D2320 p;
					p.x = x - 4;
					p.y = y - 4;
					p.brightness = (float)sum * (1.0f / 765.0f);
					lit.push_back(p);
				}
			}
		}
		if (lit.size() > 1)
			passed = true;
		image->Release();
	}
	return passed;
}
#pragma code_seg()
