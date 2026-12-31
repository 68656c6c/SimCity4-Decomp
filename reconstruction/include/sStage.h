#ifndef SC4_SSTAGE_H
#define SC4_SSTAGE_H

#include "gzcom.h"

namespace nSGLDX7
{
class IDirect3DDevice7;
class cTexMgr;

// one texture stage's cached state (0x80 bytes)
struct sStage
{
	uint8_t dirty;           // +0x00
	uint8_t enabled;         // +0x01
	uint8_t flag02;
	uint8_t pad03;
	uint32_t texture;        // +0x04
	uint32_t unknown08;
	uint32_t wrapS, wrapT, minFilter, magFilter;   // +0x0C (texture parameters)
	uint32_t texEnvParam;    // +0x1C
	uint32_t combineChanged; // +0x20
	uint32_t rgbMode;        // +0x24
	uint32_t alphaMode;      // +0x28
	uint32_t rgbSource[3];   // +0x2C
	uint32_t alphaSource[3]; // +0x38
	uint32_t rgbOperand[3];  // +0x44
	uint32_t alphaOperand[3];// +0x50
	uint32_t rgbScale;       // +0x5C
	uint32_t alphaScale;     // +0x60
	uint32_t rest[7];        // +0x64
	sStage();                // 0x00882090
	sStage(const sStage &o) { memcpy(this, &o, sizeof(sStage)); }
	bool Update(uint32_t index, IDirect3DDevice7 *dev, cTexMgr *tm);   // 0x00884320
	void Apply(uint32_t index, IDirect3DDevice7 *dev);   // 0x00884500
	long ApplyRgb(uint32_t stage, IDirect3DDevice7 *dev);     // 0x00882100
	long ApplyAlpha(uint32_t stage, IDirect3DDevice7 *dev);   // 0x00882300
};
}  // namespace nSGLDX7

#endif
