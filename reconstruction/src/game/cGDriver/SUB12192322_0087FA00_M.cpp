// The OpenGL driver's set-up after the window is attached: reads the
// extension list, finds their entry points, fetches the chosen video mode,
// and appends the GL vendor and version to the driver info string.
#include "GLDriver.h"
#include "cRZString.h"

namespace nSGLGL
{

#pragma code_seg(".text$0087FA00")
void cGDriver::InitViewport(int32_t modeIndex)
{
	ParseExtensions();
	LoadExtensions();
	GetVideoModeInfo(modeIndex, mode);
	cRZString info;
	driverInfo = gDriverInfo;
	const char *text = (const char *)glGetString(GL_VENDOR);
	if (text)
		info += text;
	info += '\n';
	text = (const char *)glGetString(GL_VERSION);
	if (text)
		info += text;
	info += '\n';
	driverInfo += info;
	driverInfo += info;
}
#pragma code_seg()

}  // namespace nSGLGL
// submitted: noratheexplora; model Claude Opus 5.5
