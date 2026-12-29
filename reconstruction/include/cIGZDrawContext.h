#ifndef SC4_CIGZDRAWCONTEXT_H
#define SC4_CIGZDRAWCONTEXT_H
// cIGZDrawContext: what a window draws with, 48 slots ("cIGZWinDraw" in the private copies).
// Names and arguments: the vtable of cGZDrawContext (0x00AC16C8, work/gx/classtables/fnslots.tsv); the return types are
// ours: void where no matched caller uses a result. An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"
#include "cRZRect.h"

class cIGZBuffer;
class cIGZDrawContextEngine;
struct cGZBufferSurfaceDesc;

class cIGZDrawContext : public cIGZUnknown
{
public:
	enum eDrawingOp { eDrawingOpForceInt = 0x7FFFFFFF };   // the original constants are not known

	virtual void PushTransform() = 0;   // slot 3
	virtual void ClipReset() = 0;
	virtual void Clip(const cRZRect &area) = 0;   // slot 5
	virtual void ClipAbsolute(const cRZRect &area) = 0;
	virtual void Offset(const cRZPoint &offset) = 0;
	virtual void OffsetAbsolute(const cRZPoint &offset) = 0;
	virtual void PopTransform() = 0;
	virtual void PushState() = 0;   // slot 10
	virtual void PopState() = 0;
	virtual cRZRect GetCanvasArea() = 0;   // by value, as the next two: 0x0082BF20
	virtual cRZRect GetClipRect() = 0;   // 0x0082BF50
	virtual cRZPoint GetOrigin() = 0;   // 0x0082C1C0
	virtual int32_t GetTransformStackDepth() = 0;   // slot 15
	virtual bool IsTargetAttached() = 0;
	virtual void SetTarget(cIGZBuffer *target) = 0;
	virtual cIGZDrawContextEngine *GetEngine() = 0;
	virtual void ResetToDefaultState() = 0;
	virtual void SetColor(uint32_t color) = 0;   // slot 21
	virtual void SetColor(uint32_t color, uint32_t secondColor) = 0;   // slot 20
	virtual void SetAlphaBlend(int32_t mode) = 0;   // slot 22
	virtual void SetBltModulate(bool enable) = 0;
	virtual void SetAntialiasing(bool enable) = 0;
	virtual void SetLineThickness(float thickness) = 0;   // slot 25
	virtual void ClearGradient() = 0;
	virtual void SetGradientTransform(const float (*matrix)[4], float, float) = 0;
	virtual void ClearBlt() = 0;
	virtual void SetBlt(cIGZUnknown *source, float, float, float, float) = 0;
	virtual void ClearBltTiling() = 0;   // slot 30
	virtual void SetBltTiling(const cRZRect &area) = 0;
	virtual void Clear() = 0;
	virtual void Point(int32_t x, int32_t y) = 0;
	virtual void Line(int32_t x1, int32_t y1, int32_t x2, int32_t y2) = 0;   // slot 34
	virtual void Fill(const cRZRect &area) = 0;
	virtual void Ellipse(int32_t, int32_t, int32_t, int32_t) = 0;
	virtual void FillEllipse(int32_t, int32_t, int32_t, int32_t) = 0;
	virtual void Blt(cIGZBuffer *source, const cRZRect &sourceArea, const cRZRect &targetArea) = 0;   // slot 38
	virtual void BltTiled(cIGZBuffer *source, const cRZRect &sourceArea, const cRZRect &targetArea, int32_t, int32_t) = 0;
	virtual void Flush() = 0;   // slot 40
	virtual bool IsSuspended() = 0;
	virtual void Suspend() = 0;
	virtual void Resume() = 0;
	virtual void Draw(eDrawingOp operation, const float *points, int32_t pointCount) = 0;   // slot 44
	virtual void DrawNoTransform(eDrawingOp operation, const float *points, int32_t pointCount) = 0;
	virtual bool Lock(cGZBufferSurfaceDesc &surface, bool) = 0;
	virtual void Unlock() = 0;   // slot 47
};

#endif
