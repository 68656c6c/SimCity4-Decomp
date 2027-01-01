// nSGLDX7::cGDriver::CreateDevice, the Direct3D 7 driver (names of members and
// helpers are inferred). Takes the DirectX objects from the D3DX context and
// sets up the 2D projection for the whole viewport.
#include "DX7Driver.h"

namespace nSGLDX7
{
struct D3DMATRIX { float m[4][4]; };
extern const D3DMATRIX kIdentityMatrix_00887A10;   // 0x00AC4B08

#pragma code_seg(".text$00887A10")
bool cGDriver::CreateDevice()
{
	long hr = CreateContext();
	if (hr)
	{
		MessageBoxA(NULL, "Could not initialize graphics card.", "Hardware Driver Error", MB_OK);
		lastError = MapHR(hr);
		return false;
	}
	if (!(deviceCaps.devCaps & 0x80000))   // D3DDEVCAPS_HWRASTERIZATION
	{
		MessageBoxA(NULL, "Driver does not support DirectX.\nThis may mean you have a Microsoft driver installed instead of the vendor driver.Try reinstalling your graphics driver.\n",
			"Hardware Driver Error", MB_OK);
		return false;
	}
	if (thisPtr)
	{
		dd = thisPtr->GetDirectDraw();
		d3d = thisPtr->GetDirect3D();
		dev = thisPtr->GetDevice();
		frontSurface = thisPtr->GetFrontSurface();
		surfB = thisPtr->GetDepthSurface();
		dev->GetViewport(&viewport);
		dev->GetRenderTarget((void **)surfA.Out());
		viewportRect.left = viewport.x;
		viewportRect.top = viewport.y;
		viewportRect.right = viewport.x + viewport.width;
		viewportRect.bottom = viewport.y + viewport.height;
		float width = (float)viewport.width;
		float height = (float)viewport.height;
		D3DMATRIX view = kIdentityMatrix_00887A10;
		D3DMATRIX projection = kIdentityMatrix_00887A10;
		dev->SetTransform(2, &view.m[0][0]);   // D3DTRANSFORMSTATE_VIEW
		MatrixMode(0);
		LoadMatrix(&kIdentityMatrix_00887A10.m[0][0]);
		projection.m[0][0] = 2.0f / width;
		projection.m[1][1] = -2.0f / height;
		projection.m[3][0] = -1.0f;
		projection.m[3][1] = 1.0f;
		projection.m[2][2] = -1.0f;
		projection.m[3][3] = 1.0f;
		MatrixMode(1);
		LoadMatrix(&projection.m[0][0]);
		MatrixMode(0);
		Clear(0x7000);
		return true;
	}
	MessageBoxA(NULL, "Internal Error.", "Hardware Driver Error", MB_OK);
	return false;
}
}  // namespace nSGLDX7
#pragma code_seg()
