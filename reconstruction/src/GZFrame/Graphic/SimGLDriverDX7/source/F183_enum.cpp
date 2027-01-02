#include "DX7Driver.h"

namespace nSGLDX7
{
template class std::vector<sDXMode>;

#pragma code_seg(".text$008882F0")
long __stdcall EnumModesCallback(void *descp, void *context)
{
	sDDSurfaceDesc2 *desc = (sDDSurfaceDesc2 *)descp;
	cGDriver *drv = (cGDriver *)context;
	sDXMode m;
	memset(&m, 0, sizeof(m));
	m.mode.index = drv->modeCount;
	m.unknown34 = drv->unknown268;
	m.mode.width = desc->width;
	m.mode.isFullscreen = true;
	m.mode.height = desc->height;
	m.mode.depth = desc->pixelFormat.data[3];
	m.mode.doubleBuffered = true;
	drv->videoModes.push_back(m);
	m.mode.index = ++drv->modeCount;
	m.mode.isFullscreen = false;
	drv->videoModes.push_back(m);
	drv->modeCount++;
	return 1;
}

}  // namespace nSGLDX7
#pragma code_seg()
