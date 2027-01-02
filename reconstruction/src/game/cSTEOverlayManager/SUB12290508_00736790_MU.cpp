#include "cIGZGDriver.h"
#include "cSTEOverlayManager.h"

struct cDriverValues { char pad_0x00[0x39c]; bool field_0x39c; };
struct cDriverInfo { char pad_0x00[0x0c]; cDriverValues *values; };   // field_0x38 of SC4DrawContext; the names are ours

// bit: the number of a tOverlayFlag, 6 kSelfLit, 5 kHeightMap, 1 kRepeated
inline bool HasFlag(const cSTEOverlayManager::cOverlay &overlay, int bit) { return ((overlay.flags >> bit) & 1) != 0; }

// a * b. operator* of the header reaches the rows through operator[] and gives the terms in another order here.
__forceinline cS3DMatrix4 Multiply(const cS3DMatrix4 &a, const cS3DMatrix4 &b)
{
	return cS3DMatrix4(
		cS3DVector4(
			(a.rows[0][0] * b.rows[0][0] + a.rows[0][1] * b.rows[1][0] + a.rows[0][2] * b.rows[2][0] + a.rows[0][3] * b.rows[3][0]),
			(a.rows[0][0] * b.rows[0][1] + a.rows[0][1] * b.rows[1][1] + a.rows[0][2] * b.rows[2][1] + a.rows[0][3] * b.rows[3][1]),
			(a.rows[0][0] * b.rows[0][2] + a.rows[0][1] * b.rows[1][2] + a.rows[0][2] * b.rows[2][2] + a.rows[0][3] * b.rows[3][2]),
			(a.rows[0][0] * b.rows[0][3] + a.rows[0][1] * b.rows[1][3] + a.rows[0][2] * b.rows[2][3] + a.rows[0][3] * b.rows[3][3])),
		cS3DVector4(
			(a.rows[1][0] * b.rows[0][0] + a.rows[1][1] * b.rows[1][0] + a.rows[1][2] * b.rows[2][0] + a.rows[1][3] * b.rows[3][0]),
			(a.rows[1][0] * b.rows[0][1] + a.rows[1][1] * b.rows[1][1] + a.rows[1][2] * b.rows[2][1] + a.rows[1][3] * b.rows[3][1]),
			(a.rows[1][0] * b.rows[0][2] + a.rows[1][1] * b.rows[1][2] + a.rows[1][2] * b.rows[2][2] + a.rows[1][3] * b.rows[3][2]),
			(a.rows[1][0] * b.rows[0][3] + a.rows[1][1] * b.rows[1][3] + a.rows[1][2] * b.rows[2][3] + a.rows[1][3] * b.rows[3][3])),
		cS3DVector4(
			(a.rows[2][0] * b.rows[0][0] + a.rows[2][1] * b.rows[1][0] + a.rows[2][2] * b.rows[2][0] + a.rows[2][3] * b.rows[3][0]),
			(a.rows[2][0] * b.rows[0][1] + a.rows[2][1] * b.rows[1][1] + a.rows[2][2] * b.rows[2][1] + a.rows[2][3] * b.rows[3][1]),
			(a.rows[2][0] * b.rows[0][2] + a.rows[2][1] * b.rows[1][2] + a.rows[2][2] * b.rows[2][2] + a.rows[2][3] * b.rows[3][2]),
			(a.rows[2][0] * b.rows[0][3] + a.rows[2][1] * b.rows[1][3] + a.rows[2][2] * b.rows[2][3] + a.rows[2][3] * b.rows[3][3])),
		cS3DVector4(
			(a.rows[3][0] * b.rows[0][0] + a.rows[3][1] * b.rows[1][0] + a.rows[3][2] * b.rows[2][0] + a.rows[3][3] * b.rows[3][0]),
			(a.rows[3][0] * b.rows[0][1] + a.rows[3][1] * b.rows[1][1] + a.rows[3][2] * b.rows[2][1] + a.rows[3][3] * b.rows[3][1]),
			(a.rows[3][0] * b.rows[0][2] + a.rows[3][1] * b.rows[1][2] + a.rows[3][2] * b.rows[2][2] + a.rows[3][3] * b.rows[3][2]),
			(a.rows[3][0] * b.rows[0][3] + a.rows[3][1] * b.rows[1][3] + a.rows[3][2] * b.rows[2][3] + a.rows[3][3] * b.rows[3][3])));
}

#pragma code_seg(".text$00736790")
void cSTEOverlayManager::DrawDecals(const cS3DMatrix4 &viewTransform, SC4DrawContext *context, const std::vector<uint32_t> &ids)
{
	if (ids.empty())
		return;
	context->SetDepthOffset(2);
	uint32_t mask = kDecal | kEnabled;
	if (static_cast<cDriverInfo *>(context->field_0x38)->values->field_0x39c)
		mask = 0x80 | kDecal | kEnabled;
	drawnDecalCount = 0;
	for (uint32_t i = 0; i < ids.size(); ++i)
	{
		const cOverlay &overlay = overlays.slots[ids[i]];
		if (overlay.next == -1 && (overlay.flags & mask) == mask)
		{
			context->SetTransparency(overlay.alpha);
			if (HasFlag(overlay, 6))
			{
				context->SetSelfLitShade(&overlay.color);
				context->driver->EnableVertexColors(false, false);
			}
			else
			{
				context->SetShade(reinterpret_cast<const cColor4 *>(&overlay.color));   // reads three floats only
				context->driver->EnableVertexColors(true, false);
			}
			context->SetRenderState(drawStates[overlay.drawMode]);
			if (overlay.texture)
				context->SetTexture(*overlay.texture.p->textureId, 0);
			else
				context->SetTexture(overlay.stringTexture->GetTextureId(), 0);
			context->SetTexFiltering(1, 7, 0);
			if (HasFlag(overlay, 5))
				context->SetTexWrapModes(3, 2, 0);
			else if (HasFlag(overlay, 1))
				context->SetTexWrapModes(3, 3, 0);
			else
				context->SetTexWrapModes(2, 2, 0);
			context->SetTexTransform4(Multiply(viewTransform, overlay.textureTransform), 0);
			DrawRect(context, overlay.cells);
			++drawnDecalCount;
		}
	}
	context->ResetTransparency();
	context->ResetShade();
	context->driver->EnableVertexColors(true, true);
}
#pragma code_seg()
