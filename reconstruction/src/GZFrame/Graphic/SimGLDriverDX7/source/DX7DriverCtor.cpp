#include "DX7Driver.h"

namespace nSGLDX7
{

void RZMemSet(void *dest, uint8_t value, uint32_t size);   // 0x0090FFB1

extern float gIdentityMatrix[16];         // 0x00B542F8

#pragma code_seg(".text$00885F90")
cGDriver::cGDriver()
	: unknown10C(0), lastError(0), curStage(0), stageCount(0), stagesDirty(false), unknown12C(7), flag130(false),
	  pixelStoreAlign(0), prevProc(0), f13C(1.0f), f140(2.0f), clearColor(0), clearDepth(1.0f), clearStencil(0),
	  vertexFormat(0), vertexStride(0), vertexFormatSize(0), unknown1BC(0), arraysDirty(false), unknown1C1(false), unknown1C2(false),
	  vertexPointer(NULL), modeCount(0), unknown1CC(0), unknown1D0(false), mode(), matrixMode(0), unknown20C(0),
	  viewport(), unknown244(2), unknown248(2), b250(false), b251(false), b252(false), b253(true), b254(false),
	  notReady(false), initialised(false), texturesEnabled(false), unknown268(-1), b26C(false), b26D(false),
	  b27C(false), b27D(false), lightingOn(false), vertexColorAmbient(true), vertexColorDiffuse(true)
{
	mode.index = (uint32_t)-1;
	RZMemSet(&viewportRect, 0, sizeof(viewportRect));
	RZMemSet(&windowRect, 0, sizeof(windowRect));
	RZMemSet(colorC, 0, sizeof(colorC));
	texMgr = new cTexMgr;
	devState = new cPrimitiveManager;
	RZMemSet(&deviceCaps, 0, sizeof(deviceCaps));
	// (a chained assignment stores right to left: the original stores 15, 10, 5, 0)
	gIdentityMatrix[0] = gIdentityMatrix[5] = gIdentityMatrix[10] = gIdentityMatrix[15] = 1.0f;
	gIdentityMatrix[12] = 0.0f;
	gIdentityMatrix[1] = gIdentityMatrix[2] = gIdentityMatrix[3] = 0.0f;
	gIdentityMatrix[13] = 0.0f;
	gIdentityMatrix[4] = gIdentityMatrix[6] = gIdentityMatrix[7] = 0.0f;
	gIdentityMatrix[14] = 0.0f;
	gIdentityMatrix[8] = gIdentityMatrix[9] = gIdentityMatrix[11] = 0.0f;
	material.diffuse[0] = 0.0f; material.diffuse[1] = 0.0f; material.diffuse[2] = 0.0f; material.diffuse[3] = 0.0f;
	material.ambient[0] = 0.0f; material.ambient[1] = 0.0f; material.ambient[2] = 0.0f; material.ambient[3] = 0.0f;
	material.specular[0] = 0.0f; material.specular[1] = 0.0f; material.specular[2] = 0.0f; material.specular[3] = 0.0f;
	material.emissive[0] = 0.0f; material.emissive[1] = 0.0f; material.emissive[2] = 0.0f; material.emissive[3] = 0.0f;
	material.power = 0.0f;
}

#pragma code_seg(".text$00886450")
cGDriver::~cGDriver()
{
	devState = NULL;
	texMgr = NULL;
	unknown10C = 0;
}

#pragma code_seg(".text$00886700")
cIGZGDriver *CreateGDriver()
{
	cGDriver *driver = new cGDriver;
	return driver;
}

}  // namespace nSGLDX7
#pragma code_seg()
