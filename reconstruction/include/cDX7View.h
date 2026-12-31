#ifndef SC4_CDX7VIEW_H
#define SC4_CDX7VIEW_H

#include "cDX7Slots.h"

struct sDX7Mode;

typedef unsigned int u32;
typedef unsigned char u8;

struct cDX7View : public cDX7Slots
{
	void ColorMultiplier(float r, float g, float b);
	void AlphaMultiplier(float a);
	u32 CountVideoModes();
	void GetVideoModeInfoCurrent(sDX7Mode &mode);
	void SetViewportFull();
	const char *GetDriverInfo();
	u32 Punt(u32 code, u8 *data);
	u32 MakeVertexFormat(u32 format);
	void SetViewport(u32 x, u32 y, u32 w, u32 h);
	void Flush();
	void DeleteTextures(u32 count, const u32 *textures);
	void LoadIdentity();
	void Enable(u32 state);
	void Disable(u32 state);
	u8 IsEnabled(u32 state);
	u32 VertexFormatStride(u32 format);
};

#endif
