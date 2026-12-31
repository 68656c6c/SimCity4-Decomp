#include "DX7Driver.h"

namespace nSGLDX7
{

#pragma code_seg(".text$00886DB0")
void cGDriver::SetClientRect(const sRect4 *r)
{
	*(sRect4 *)colorC = *r;
}

#pragma code_seg(".text$008870B0")
void cGDriver::ReleaseAll()
{
	if (dev)
	{
		for (int i = 0; i < deviceCaps.textureBlendStages; i++)
			dev->SetTexture(i, 0);
	}
	ClearBufferRegions();
	DEVREL(surfA);
	DEVREL(dev2);
	DEVREL(surfB);
	DEVREL(surfC);
	DEVREL(dev);
	DEVREL(d3d);
	DEVREL(dd);
	{ IUnkT *t_ = thisPtr.p; if (t_) { thisPtr.p = 0; t_->Release(); } }
	b250 = false;
	b251 = false;
}

#pragma code_seg(".text$008871C0")
void cGDriver::BeginScene()
{
	if (!b254 && dev)
	{
		lastError = 0;
		long hr = dev->BeginScene();
		if (hr)
		{
			lastError = MapHR(hr);
			if (hr < 0 && hr != (long)0x887602F8)
				goto skip;
		}
		b254 = true;
skip:
		std::fill(stages.begin(), stages.end(), sStage());
		if (b2D1)
			static_cast<cIGZGDriver *>(this)->Clear(0x4000);
	}
}

#pragma code_seg(".text$00887260")
void cGDriver::EndScene()
{
	if (b254 && dev)
	{
		long hr = dev->EndScene();
		if (hr)
			lastError = MapHR(hr);
		b254 = false;
	}
}

#pragma code_seg(".text$008872A0")
void cGDriver::InitRenderStates()
{
	dev->SetRenderState(0x16, 1);
	dev->SetRenderState(0x1A, 1);
	dev->SetRenderState(0x29, 0);
	dev->SetRenderState(0x1D, 0);
	dev->SetRenderState(0x1B, 0);
	dev->SetRenderState(4, 1);
	dev->SetRenderState(0xE, 1);
	dev->SetRenderState(0x17, 4);
	dev->SetRenderState(0xF, 0);
	dev->SetRenderState(0x1C, 0);
	dev->SetRenderState(8, 3);
	dev->SetRenderState(0x34, 0);
	dev->SetRenderState(0x35, 1);
	dev->SetRenderState(0x36, 6);
	dev->SetRenderState(0x37, 1);
	dev->SetRenderState(0x38, 8);
	dev->SetRenderState(0x39, 1);
	dev->SetRenderState(0x3A, 1);
	dev->SetRenderState(0x3B, 1);
	dev->SetRenderState(0x3C, (uint32_t)-1);
	dev->SetRenderState(0x8B, 0);
	dev->SetRenderState(0x89, 0);
	dev->SetRenderState(0x93, 1);
	dev->SetRenderState(0x91, 1);
	dev->SetRenderState(0x92, 0);
	dev->SetRenderState(0x8D, 1);
	lightingOn = false;
	b2D1 = false;
	vertexColorAmbient = true;
	vertexColorDiffuse = true;
	dev->SetTextureStageState(0, 1, 2);
	dev->SetTextureStageState(0, 0xC, 1);
	dev->SetTextureStageState(0, 0xB, 0);
	dev->SetTextureStageState(0, 0x10, 1);
	dev->SetTextureStageState(0, 0x11, 1);
	dev->SetTextureStageState(0, 0x12, 1);
	dev->SetTextureStageState(0, 2, 2);
	dev->SetTextureStageState(0, 3, 0);
	dev->SetTextureStageState(0, 4, 2);
	dev->SetTextureStageState(0, 5, 2);
	dev->SetTextureStageState(0, 6, 0);
	dev->SetTextureStageState(1, 1, 1);
	dev->SetTexture(0, 0);
	stagesDirty = true;
	for (uint32_t i = 0; i < stageCount; i++)
		stages[i].dirty = 1;
}

#pragma code_seg(".text$00887680")
void cGDriver::GetVideoModeInfo(uint32_t index, sGDMode &m)
{
	if (index >= modeCount)
	{
		lastError = 2;
		return;
	}
	m = videoModes[index].mode;
}

struct s28 { uint32_t d[10]; };
template class std::vector<sDXMode>;
template class std::vector<sStage>;
template class std::vector<s28>;
// @place 00886F50 ??$__uninitialized_copy@PBUsDXMode@nSGLDX7@@PAU12@@_STL@@YAPAUsDXMode@nSGLDX7@@PBU12@0PAU12@ABU__false_type@0@@Z
// @place 00887650 ??$__uninitialized_fill_n@PAUsStage@nSGLDX7@@IU12@@_STL@@YAPAUsStage@nSGLDX7@@PAU12@IABU12@ABU__false_type@0@@Z
// @place 00887650 ??$uninitialized_fill_n@PAUsStage@nSGLDX7@@IU12@@_STL@@YAPAUsStage@nSGLDX7@@PAU12@IABU12@@Z
// @place 00887610 ??$__uninitialized_copy@PBUsStage@nSGLDX7@@PAU12@@_STL@@YAPAUsStage@nSGLDX7@@PBU12@0PAU12@ABU__false_type@0@@Z
// @place 00886F80 ??$__uninitialized_copy@PBUs28@nSGLDX7@@PAU12@@_STL@@YAPAUs28@nSGLDX7@@PBU12@0PAU12@ABU__false_type@0@@Z
// @place 00886F20 ??$fill@PAUsStage@nSGLDX7@@U12@@_STL@@YAXPAUsStage@nSGLDX7@@0ABU12@@Z
// @place 00886FB0 ??$__copy@PAUsDXMode@nSGLDX7@@PAU12@H@_STL@@YAPAUsDXMode@nSGLDX7@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00887050 ??$__copy_backward@PAUsStage@nSGLDX7@@PAU12@H@_STL@@YAPAUsStage@nSGLDX7@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00887000 ??$__copy@PAUsStage@nSGLDX7@@PAU12@H@_STL@@YAPAUsStage@nSGLDX7@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00886FB0 ??$__copy@PBUsDXMode@nSGLDX7@@PAU12@H@_STL@@YAPAUsDXMode@nSGLDX7@@PBU12@0PAU12@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00887000 ??$__copy@PBUsStage@nSGLDX7@@PAU12@H@_STL@@YAPAUsStage@nSGLDX7@@PBU12@0PAU12@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 00886F50 ??$__uninitialized_copy@PAUsDXMode@nSGLDX7@@PAU12@@_STL@@YAPAUsDXMode@nSGLDX7@@PAU12@00ABU__false_type@0@@Z
// @place 00887610 ??$__uninitialized_copy@PAUsStage@nSGLDX7@@PAU12@@_STL@@YAPAUsStage@nSGLDX7@@PAU12@00ABU__false_type@0@@Z
// @place 00886F80 ??$__uninitialized_copy@PAUs28@nSGLDX7@@PAU12@@_STL@@YAPAUs28@nSGLDX7@@PAU12@00ABU__false_type@0@@Z
// @place 00887D80 ?_M_insert_overflow@?$vector@UsDXMode@nSGLDX7@@V?$allocator@UsDXMode@nSGLDX7@@@_STL@@@_STL@@IAEXPAUsDXMode@nSGLDX7@@ABU34@ABU__false_type@2@I_N@Z
// @place 00887C80 ?_M_insert_overflow@?$vector@UsStage@nSGLDX7@@V?$allocator@UsStage@nSGLDX7@@@_STL@@@_STL@@IAEXPAUsStage@nSGLDX7@@ABU34@ABU__false_type@2@I_N@Z
// @place 00887EA0 ?_M_insert_overflow@?$vector@Us28@nSGLDX7@@V?$allocator@Us28@nSGLDX7@@@_STL@@@_STL@@IAEXPAUs28@nSGLDX7@@ABU34@ABU__false_type@2@I_N@Z
// @place 008882B0 ?push_back@?$vector@Us28@nSGLDX7@@V?$allocator@Us28@nSGLDX7@@@_STL@@@_STL@@QAEXABUs28@nSGLDX7@@@Z
// @place 00887FD0 ?_M_fill_insert@?$vector@UsStage@nSGLDX7@@V?$allocator@UsStage@nSGLDX7@@@_STL@@@_STL@@QAEXPAUsStage@nSGLDX7@@IABU34@@Z


// callback of EnumTextureFormats (0x008883F0)
long __stdcall EnumTexFormatsCallback(void *format, void *context);

struct sEnumTexCtx
{
	uint32_t format;
	bool found;
};

uint32_t CountSetBits(uint32_t value);   // 0x00886DE0
extern const uint32_t kPixTab[9][5];   // 0x00AC49F0

struct sEnumTexCtx2
{
	std::vector<s28> *list;
	bool found;
};

#pragma code_seg(".text$008883F0")
long __stdcall EnumTexFormatsCallback(void *fmtp, void *context)
{
	sDDPixelFormat *fmt = (sDDPixelFormat *)fmtp;
	sEnumTexCtx2 *ctx = (sEnumTexCtx2 *)context;
	if (fmt->data[1] & 4)
	{
		uint32_t fc = fmt->data[2];
		if ((fc & 0xFFFFFF) != 0x545844)
			return 1;
		int idx = (int)(fc >> 24) - 0x31;
		if (idx < 0 || idx > 4)
			return 1;
		ctx->found = true;
		s28 e;
		e.d[6] = fmt->data[3];
		e.d[4] = fmt->data[1];
		e.d[5] = fmt->data[2];
		e.d[0] = fmt->data[7];
		e.d[3] = fmt->data[6];
		e.d[1] = fmt->data[4];
		e.d[2] = fmt->data[5];
		e.d[7] = CountSetBits(e.d[1] | e.d[2] | e.d[3]);
		e.d[8] = CountSetBits(e.d[0]);
		e.d[9] = idx + 9;
		ctx->list->push_back(e);
	}
	if ((fmt->data[1] & 0xEBE3A) != 0 || !(fmt->data[1] & 0x40) || fmt->data[3] <= 8)
		return 1;
	int i;
	for (i = 8; i >= 0; i--)
	{
		if (fmt->data[3] == kPixTab[i][0] && fmt->data[7] == kPixTab[i][1] && fmt->data[4] == kPixTab[i][2]
			&& fmt->data[5] == kPixTab[i][3] && fmt->data[6] == kPixTab[i][4])
			break;
	}
	if (i < 0)
		return 1;
	s28 e;
	e.d[6] = fmt->data[3];
	e.d[4] = fmt->data[1];
	e.d[5] = fmt->data[2];
	e.d[0] = fmt->data[7];
	e.d[3] = fmt->data[6];
	e.d[1] = fmt->data[4];
	e.d[2] = fmt->data[5];
	uint32_t v = e.d[1] | e.d[2] | e.d[3];
	uint32_t n = 0;
	while (v) { v &= v - 1; n++; }
	e.d[7] = n;
	uint32_t a = e.d[0];
	n = 0;
	while (a) { a &= a - 1; n++; }
	e.d[8] = n;
	e.d[9] = i;
	ctx->list->push_back(e);
	return 1;
}
#pragma code_seg()

#pragma code_seg(".text$00888590")
bool cGDriver::FindTextureFormat(uint32_t unused, uint32_t format, bool *found)
{
	sEnumTexCtx ctx;
	ctx.format = format;
	ctx.found = false;
	long hr = dev->EnumTextureFormats((void *)EnumTexFormatsCallback, &ctx);
	if (hr < 0)
	{
		lastError = MapHR(hr);
		return false;
	}
	*found = ctx.found;
	return true;
}


extern const char *gWindowClassName;   // 0x00B12288

#pragma code_seg(".text$008880F0")
void cGDriver::ShutdownDriver()
{
	SetVideoMode(-1, 0, false, false);
	videoModes.clear();
	modeCount = 0;
	UnregisterClassA(gWindowClassName, GetModuleHandleA(NULL));
	DEVREL(dd);
	DEVREL(d3d);
	DEVREL(dev);
	DEVREL(dev2);
	DEVREL(surfA);
	DEVREL(surfB);
}

#pragma code_seg(".text$008881D0")
void cGDriver::ReleaseDeviceResources()
{
	if (b254 && dev)
	{
		long hr = dev->EndScene();
		if (hr)
			lastError = MapHR(hr);
		b254 = false;
	}
	for (uint32_t i = 0; i < stageCount; i++)
	{
		if (dev)
			dev->SetTexture(i, 0);
	}
	stageCount = 0;
	stages.clear();
	texMgr->Reset();
	devState->Reset();
	ReleaseAll();
	texturesEnabled = false;
}

#pragma code_seg(".text$008886E0")
bool cGDriver::EnumModeCaps(void *list)
{
	IDirect3DDevice7 *d3dDev = (IDirect3DDevice7 *)thisPtr->V5();
	d3dDev->GetCaps(&deviceCaps);
	stageCount = deviceCaps.textureBlendStages;
	stages.resize(stageCount);
	sDDPixelFormat pf;
	pf.data[0] = 0x20;
	long hr = surfA->GetPixelFormat(&pf);
	if (hr)
		lastError = MapHR(hr);
	FillModeCaps(deviceCaps, &videoModes[mode.index]);
	videoModes[mode.index].mode.alphaColorMask = pf.data[7];
	videoModes[mode.index].mode.redColorMask = pf.data[4];
	videoModes[mode.index].mode.blueColorMask = pf.data[6];
	videoModes[mode.index].mode.greenColorMask = pf.data[5];
	bool found = false;
	bool ok = FindTextureFormat(videoModes[mode.index].unknown34, (uint32_t)list, &found);
	if (found)
		videoModes[mode.index].mode.supportsDxtTextures = true;
	return ok;
}


#pragma code_seg(".text$008877A0")
LRESULT CALLBACK cGDriver::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	cGDriver *drv = (cGDriver *)GetWindowLongA(hwnd, GWL_USERDATA);
	switch (msg)
	{
	case WM_MOVE:
		if (!drv)
			break;
		if (drv->b250 && drv->b252)
		{
			drv->EndScene();
			RECT rc;
			GetClientRect(hwnd, &rc);
			ClientToScreen(hwnd, (POINT *)&rc.left);
			drv->MoveWindowRect((short)rc.left, (short)rc.top);
			drv->BeginScene();
		}
		break;
	case WM_SIZE:
		if (!drv)
			break;
		if (wParam == 4 || wParam == 1)
			drv->b250 = false;
		else
			drv->b250 = true;
		if (drv->b250 && drv->b251 && drv->b252)
		{
			drv->b251 = false;
			drv->EndScene();
			RECT rc;
			GetClientRect(hwnd, &rc);
			ClientToScreen(hwnd, (POINT *)&rc.left);
			ClientToScreen(hwnd, (POINT *)&rc.right);
			drv->SetClientRect((sRect4 *)&rc);
			drv->b251 = true;
		}
		break;
	case WM_PAINT:
		if (!drv)
			break;
		if (drv->dev && !drv->b251 && !drv->b252)
		{
			drv->RefreshWindow(hwnd, 1);
			return 1;
		}
		break;
	case WM_GETMINMAXINFO:
	{
		MINMAXINFO *info = (MINMAXINFO *)lParam;
		info->ptMinTrackSize.x = 100;
		info->ptMinTrackSize.y = 100;
		if (!drv)
			break;
		if ((int)drv->mode.index >= 0)
		{
			RECT rc;
			rc.left = 0;
			rc.top = 0;
			rc.right = drv->mode.width;
			rc.bottom = drv->mode.height;
			if (AdjustWindowRect(&rc, GetWindowLongA(hwnd, GWL_STYLE), GetMenu(hwnd) != NULL))
			{
				info->ptMaxSize.x = rc.right - rc.left;
				info->ptMaxSize.y = rc.bottom - rc.top;
				info->ptMaxTrackSize.x = info->ptMaxSize.x;
				info->ptMaxTrackSize.y = info->ptMaxSize.y;
			}
		}
		break;
	}
	case WM_COMMAND:
		if ((WORD)wParam == 0xF170)
			return 1;
		break;
	}
	if (drv)
	{
		WNDPROC proc = drv->prevProc;
		return proc(hwnd, msg, wParam, lParam);
	}
	return DefWindowProcA(hwnd, msg, wParam, lParam);
}

long CreateDXContextEx(int32_t choice, bool fullscreen, bool flag, HWND hwnd, int32_t a5, int32_t a6, int32_t w, int32_t h, IUnkT **out);   // 0x0088C5F0

#pragma code_seg(".text$008876C0")
long cGDriver::CreateContext()
{
	RECT windowRect, clientRect;
	GetWindowRect((HWND)unknown10C, &windowRect);
	GetClientRect((HWND)unknown10C, &clientRect);
	{ IUnkT *t_ = thisPtr.p; if (t_) { thisPtr.p = 0; t_->Release(); } }
	long hr = CreateDXContextEx(unknown268, !b252, b253, (HWND)unknown10C, 0x10, mode.doubleBuffered ? 2 : 0,
		clientRect.right - clientRect.left, clientRect.bottom - clientRect.top, &thisPtr.p);
	if (hr)
		return hr;
	b250 = b251 = true;
	cRZAutoRefCount<IDirect3DDevice7> d3dDev((IDirect3DDevice7 *)thisPtr->V5());
	d3dDev->GetCaps(&deviceCaps);
	return 0;
}


#pragma code_seg(".text$00885DD0")
void cGDriver::FlushStages()
{
	if (stagesDirty)
	{
		uint32_t i = 0;
		while (i < stages.size())
		{
			if (stages[i].dirty)
			{
				IDirect3DDevice7 *d = dev.p;
				cTexMgr *tm = texMgr;
				sStage *s = &stages[i];
				s->dirty = 0;
				if (s->Update(i, d, tm) && s->combineChanged != s->texEnvParam)
				{
					s->combineChanged = s->texEnvParam;
					s->Apply(i, d);
				}
			}
			i++;
		}
		stagesDirty = false;
	}
}


}  // namespace nSGLDX7
#pragma code_seg()
