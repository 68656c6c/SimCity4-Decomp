#ifndef SC4_CIGZGDRIVER_H
#define SC4_CIGZGDRIVER_H
// cIGZGDriver (IID 0xA4554849, asked for in 0x00990210): 83 slots. Three drivers implement it: OpenGL (vtable 0x00AC36D0), DirectX 7
// (0x00AC4660) and the one with the vtable 0x00ACC4D8.
// The table of the class itself, all pure, is 0x00AC3538.
// Names: Mac class tables (work/gx/classtables) and the Mac names in names/mac64_pairs.tsv, which use the class without a namespace.
// Arguments: the bytes that the functions of the DirectX 7 table pop; types and const as in the Mac names where they are known. Parameter names without a known meaning are numbered.
// cl gives overloads their slots in the reverse order of their declarations. Which overload has which slot shows in the OpenGL driver: slot 57
// reads the table of combine modes (0x00B121BC), 56 of sources (0x00B121F4), 55 of operands (0x00B12204), 54 of scales (0x00B1222C); slots 28
// and 31 translate an integer parameter (0x00B12140, 0x00B121A0), slots 27 and 30 take a pointer.
// GLDriver.h still has its own copy in the namespace nSGLGL.
#include <stddef.h>
#include "gzcom.h"

typedef int intptr_t;

struct cGDCombiner;

// The values are those of the tables in GLDriver.h; only the types are needed here.
enum eGDElementType {};
enum eGDTextureStageCombineScaleParamType {};
enum eGDTextureStageCombineScaleParam {};
enum eGDTextureStageCombineOperandParamType {};
enum eGDBlend {};
enum eGDTextureStageCombineSourceParamType {};
enum eGDTextureStageCombineSourceParam {};
enum eGDTextureStageCombineParamType {};
enum eGDTextureStageCombineModeParam {};

// One video mode, 0x34 bytes. It is filled by GetVideoModeInfo (DirectX 7: 0x00886E10, 0x00887680).
struct sGDMode
{
	uint32_t index;
	uint32_t width;
	uint32_t height;
	uint32_t depth;
	uint32_t alphaColorMask;
	uint32_t redColorMask;
	uint32_t greenColorMask;
	uint32_t blueColorMask;
	bool isFullscreen;                  // +0x20
	bool supportsStencilBuffer;         // +0x21
	bool doubleBuffered;                // +0x22
	uint8_t unknown23;
	uint32_t textureStageCount;         // +0x24
	bool supportsMultitexture;          // +0x28
	bool supportsTextureEnvCombine;     // +0x29
	bool supportsNvTextureEnvCombine4;
	bool supportsFogCoord;
	bool supportsDxtTextures;
	uint8_t unknown2D;
	uint8_t unknown2E;
	bool unknown2F;
	bool isHardware;                    // +0x30, our name: set by the OpenGL and DirectX 7 drivers (0x0087F718, 0x00886E87), clear in the third one (0x008E2886); 0x0044C320 reports "Could not initialize the hardware driver" when it is clear although that driver was chosen
	uint8_t unknown31[3];
};

namespace sGDModeChecks
{
	typedef char SizeIs0x34[sizeof(sGDMode) == 0x34 ? 1 : -1];
	typedef char AtIsFullscreen[offsetof(sGDMode, isFullscreen) == 0x20 ? 1 : -1];
	typedef char AtTextureStageCount[offsetof(sGDMode, textureStageCount) == 0x24 ? 1 : -1];
	typedef char AtSupportsMultitexture[offsetof(sGDMode, supportsMultitexture) == 0x28 ? 1 : -1];
	typedef char AtIsHardware[offsetof(sGDMode, isHardware) == 0x30 ? 1 : -1];
}

class cIGZGDriver : public cIGZUnknown
{
public:
	virtual void DrawArrays(uint32_t gdPrimType, int32_t first, int32_t count) = 0;   // slot 3
	virtual void DrawElements(uint32_t gdPrimType, int32_t count, uint32_t gdType, const void *indices) = 0;   // slot 4
	virtual void InterleavedArrays(uint32_t gdVertexFormat, int32_t stride, const void *pointer) = 0;   // slot 5
	virtual uint32_t MakeVertexFormat(uint32_t count, eGDElementType *elementTypes) = 0;   // slot 7
	virtual uint32_t MakeVertexFormat(uint32_t gdVertexFormat) = 0;   // slot 6
	virtual uint32_t VertexFormatStride(uint32_t gdVertexFormat) const = 0;   // slot 8
	virtual uint32_t VertexFormatElementOffset(uint32_t format, uint32_t elementType, uint32_t index) const = 0;   // slot 9
	virtual uint32_t VertexFormatNumElements(uint32_t format, uint32_t elementType) const = 0;   // slot 10
	virtual void Clear(uint32_t gdBufferBits) = 0;   // slot 11
	virtual void ClearColor(float r, float g, float b, float a) = 0;   // slot 12
	virtual void ClearDepth(double depth) = 0;   // slot 13
	virtual void ClearStencil(int32_t s) = 0;   // slot 14
	virtual void ColorMask(bool mask) = 0;   // slot 15
	virtual void DepthFunc(uint32_t gdTestFunc) = 0;   // slot 16
	virtual void DepthMask(bool mask) = 0;   // slot 17
	virtual void StencilFunc(uint32_t gdTestFunc, int32_t ref, uint32_t mask) = 0;   // slot 18
	virtual void StencilMask(uint32_t mask) = 0;   // slot 19
	virtual void StencilOp(uint32_t fail, uint32_t zfail, uint32_t zpass) = 0;   // slot 20
	virtual void BlendFunc(uint32_t src, uint32_t dst) = 0;   // slot 21
	virtual void AlphaFunc(uint32_t gdTestFunc, float ref) = 0;   // slot 22
	virtual void ShadeModel(uint32_t gdShade) = 0;   // slot 23
	virtual void BindTexture(uint32_t gdTextureTarget, uint32_t texture) = 0;   // slot 24
	virtual void TexImage2D(uint32_t target, int32_t level, int32_t internalFormat, int32_t width, int32_t height, int32_t border, uint32_t format, uint32_t type, const void *pixels) = 0;   // slot 25
	virtual void PixelStore(uint32_t gdParameter, int32_t param) = 0;   // slot 26
	virtual void TexEnv(uint32_t target, uint32_t paramType, int32_t param) = 0;   // slot 28
	virtual void TexEnv(uint32_t target, uint32_t paramType, const float *params) = 0;   // slot 27
	virtual void TexParameter(uint32_t target, uint32_t paramType, int32_t param) = 0;   // slot 29
	virtual void Fog(uint32_t paramType, uint32_t param) = 0;   // slot 31
	virtual void Fog(uint32_t paramType, const float *params) = 0;   // slot 30
	virtual void ColorMultiplier(float r, float g, float b) = 0;   // slot 32
	virtual void AlphaMultiplier(float a) = 0;   // slot 33
	virtual void EnableVertexColors(bool ambient, bool diffuse) = 0;   // slot 34
	virtual void GenTextures(int32_t count, uint32_t *textures) = 0;   // slot 35
	virtual void DeleteTextures(int32_t count, const uint32_t *textures) = 0;   // slot 36
	virtual bool IsTexture(uint32_t texture) = 0;   // slot 37
	virtual void PrioritizeTextures(int32_t count, const uint32_t *textures, const float *priorities) = 0;   // slot 38
	virtual bool AreTexturesResident(int32_t count, const uint32_t *textures, bool *residences) = 0;   // slot 39
	virtual void MatrixMode(uint32_t gdMatrixTarget) = 0;   // slot 40
	virtual void LoadMatrix(const float *m) = 0;   // slot 41
	virtual void LoadIdentity() = 0;   // slot 42
	virtual void Flush() = 0;   // slot 43
	virtual void Enable(uint32_t gdDriverState) = 0;   // slot 44
	virtual void Disable(uint32_t gdDriverState) = 0;   // slot 45
	virtual bool IsEnabled(uint32_t gdDriverState) = 0;   // slot 46
	virtual void GetBoolean(uint32_t gdParameter, bool *out) = 0;   // slot 47
	virtual void GetInteger(uint32_t gdParameter, int32_t *out) = 0;   // slot 48
	virtual void GetFloat(uint32_t gdParameter, float *out) = 0;   // slot 49
	virtual uint32_t GetError() = 0;   // slot 50
	virtual void TexStage(uint32_t stage) = 0;   // slot 51
	virtual void TexStageCoord(uint32_t gdTexCoordSource) = 0;   // slot 52
	virtual void TexStageMatrix(const float *m, uint32_t unknown2, uint32_t unknown3, uint32_t gdTexMatFlags) = 0;   // slot 53
	virtual void TexStageCombine(eGDTextureStageCombineParamType type, eGDTextureStageCombineModeParam param) = 0;   // slot 57
	virtual void TexStageCombine(eGDTextureStageCombineSourceParamType type, eGDTextureStageCombineSourceParam param) = 0;   // slot 56
	virtual void TexStageCombine(eGDTextureStageCombineOperandParamType type, eGDBlend param) = 0;   // slot 55
	virtual void TexStageCombine(eGDTextureStageCombineScaleParamType type, eGDTextureStageCombineScaleParam param) = 0;   // slot 54
	virtual void SetTexture(uint32_t texture, uint32_t stage) = 0;   // slot 58
	virtual intptr_t GetTexture(uint32_t stage) const = 0;   // slot 59
	virtual intptr_t CreateTexture(uint32_t internalFormat, uint32_t width, uint32_t height, uint32_t levels, uint32_t gdTexHintFlags) = 0;   // slot 60
	virtual void LoadTextureLevel(uint32_t texture, uint32_t level, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t format, uint32_t type, uint32_t stride, const void *pixels) = 0;   // slot 61
	virtual void SetCombiner(const cGDCombiner &combiner, uint32_t stage) = 0;   // slot 62
	virtual uint32_t CountVideoModes() = 0;   // slot 63
	virtual void GetVideoModeInfo(uint32_t index, sGDMode &mode) = 0;   // slot 65
	virtual void GetVideoModeInfo(sGDMode &mode) = 0;   // slot 64
	virtual void SetVideoMode(int32_t index, void *window, bool unknown3, bool unknown4) = 0;   // slot 66
	virtual void PolygonOffset(uint32_t units) = 0;   // slot 67
	virtual void BitBlt(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool unknown8, const void *unknown9) = 0;   // slot 68
	virtual void StretchBlt(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool unknown10, const void *unknown11) = 0;   // slot 69
	virtual void BitBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool unknown8, const void *unknown9, uint32_t unknown10) = 0;   // slot 70
	virtual void StretchBltAlpha(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool unknown10, const void *unknown11, uint32_t unknown12) = 0;   // slot 71
	virtual void BitBltAlphaModulate(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t format, uint32_t type, const void *pixels, bool unknown8, const void *unknown9, uint32_t unknown10) = 0;   // slot 72
	virtual void StretchBltAlphaModulate(int32_t x, int32_t y, int32_t width, int32_t height, int32_t srcWidth, int32_t srcHeight, uint32_t format, uint32_t type, const void *pixels, bool unknown10, const void *unknown11, uint32_t unknown12) = 0;   // slot 73
	virtual void SetViewport() = 0;   // slot 75
	virtual void SetViewport(int32_t x, int32_t y, int32_t width, int32_t height) = 0;   // slot 74
	virtual void GetViewport(int32_t rect[4]) = 0;   // slot 76
	virtual const char *GetDriverInfo() = 0;   // slot 77
	virtual uint32_t GetGZCLSID() const = 0;   // slot 78
	virtual bool Init() = 0;   // slot 79
	virtual bool Shutdown() = 0;   // slot 80
	virtual bool IsDeviceReady() = 0;   // slot 81
	virtual bool Punt(uint32_t code, void *data) = 0;   // slot 82
};

#endif
