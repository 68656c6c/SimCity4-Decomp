// The root interface has no vtable stores in this object (see gzcom.h); the default string constructor is expanded.
#define GZ_UNKNOWN_NOVTABLE
#include "cGZWin.h"

// Draws one item of the lot configuration editor: its area, outline, shadow, the mark at its front side and its height.

#include "cIGZBuffer.h"
#include "cIGZFont.h"
void FloodFill_0047CF90(cIGZBuffer *canvas, int32_t x, int32_t y, uint32_t color);   // 0x008DA370
bool BlendRect_0047CF90(uint32_t color, float alpha, cIGZBuffer *canvas, const cRZRect &rect, const cRZRect &clip);   // 0x00988ED0
bool DrawRectOutline_0047CF90(cIGZBuffer *canvas, const cRZRect &rect, uint32_t color, int32_t thickness);   // 0x00931180

struct cRectF_0047CF90
{
	cRectF_0047CF90(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {}
	float left, top, right, bottom;
};

// First and last row of a small box.
struct cRowSpan_0047CF90
{
	int32_t top, bottom;
};

// A rectangle placed on the lot by the configuration editor.
struct cLotEditorItem_0047CF90
{
	uint8_t type;            // +0x00
	uint8_t unknown01;
	uint8_t frontSide;       // +0x02
	bool showCross;          // +0x03
	uint32_t unknown04;
	float height;            // +0x08
	uint32_t unknown0C;
	float right, bottom;     // +0x10
	float left, top;         // +0x18
	uint32_t hasShadow;      // +0x20

	cRectF_0047CF90 GetArea() const { return cRectF_0047CF90(left, top, right, bottom); }
};

class cSC4WinLotConfigurationEditor : public cGZWin
{
public:
	void DrawItem(const cLotEditorItem_0047CF90 *item, cIGZBuffer *canvas);
	void GetLotArea_0047CF90(cRZRect *area);   // 0x0047B390
	void GetItemColor_0047CF90(const cLotEditorItem_0047CF90 *item, uint8_t *red, uint8_t *green, uint8_t *blue, float *alpha);   // 0x0047A930

	// The original divides each value by the scale here; for the rectangle it computes 1 / scale once per pair.
	void LotToWindow_0047CF90(float x, float y, int32_t &windowX, int32_t &windowY) const
	{
		windowX = (int32_t)(x / mScale);
		windowY = (int32_t)(y / mScale);
	}
	void LotToWindow_0047CF90(const cRectF_0047CF90 &lotArea, cRZRect &windowArea) const
	{
		LotToWindow_0047CF90(lotArea.left, lotArea.top, windowArea.left, windowArea.top);
		LotToWindow_0047CF90(lotArea.right, lotArea.bottom, windowArea.right, windowArea.bottom);
	}
private:
	uint8_t pad_0xD8[0x130 - 0xd8];
	cIGZFont *mFont;                    // +0x130
	uint8_t pad_0x134[0x1ac - 0x134];
	float mScale;                             // +0x1AC
	const cLotEditorItem_0047CF90 *mSelectedItem;      // +0x1B0
};

#pragma code_seg(".text$0047CF90")
void cSC4WinLotConfigurationEditor::DrawItem(const cLotEditorItem_0047CF90 *item, cIGZBuffer *canvas)
{
	if (item->type == 3)
	{
		uint32_t color = MakeFillColor(0, 0x48, 0x48);
		cRZRect lot;
		GetLotArea_0047CF90(&lot);
		if (canvas->Lock(0x8400))
		{
			FloodFill_0047CF90(canvas, lot.right + 2, lot.top + 6, color);
			FloodFill_0047CF90(canvas, lot.left + 6, lot.bottom + 2, color);
			canvas->Unlock(0x8400);
		}
	}
	else
	{
		cRZRect clip(0, 0, 0x7fffffff, 0x7fffffff);
		{
			cRZRect lot;
			GetLotArea_0047CF90(&lot);
			clip.right = lot.right;
			clip.bottom = lot.bottom;
		}

		cRZRect area;
		uint32_t color;
		cRZPoint center;   // as points, not single ints: only then the rectangles share stack slots as in the original
		{
			cRectF_0047CF90 lotArea = item->GetArea();
			LotToWindow_0047CF90(lotArea, area);

			{
				float alpha;
				{
					uint8_t red = 0, green = 0, blue = 0;
					alpha = 1.0f;
					GetItemColor_0047CF90(item, &red, &green, &blue, &alpha);
					color = MakeFillColor(red, green, blue);
				}
				BlendRect_0047CF90(color, alpha, canvas, cRZRect(area), clip);
			}

			if (canvas->Lock(0x8008))
			{
				cRZRect box(area);
				float white = MakeFillColor(0xff, 0xff, 0xff);
				if (mSelectedItem == item)
					DrawRectOutline_0047CF90(canvas, box, (uint32_t)white, 1);
				else
					DrawRectOutline_0047CF90(canvas, box, color, 1);
				canvas->Unlock(0x8008);
			}

			if (item->hasShadow && canvas->Lock(0x8004))
			{
				canvas->DrawLine(area.right, area.top + 1, area.right + 3, area.top + 4, color, 1);
				canvas->DrawLine(area.right + 3, area.top + 4, area.right + 3, area.bottom + 3, color, 1);
				canvas->DrawLine(area.right, area.bottom, area.right + 3, area.bottom + 3, color, 1);
				canvas->DrawLine(area.left + 1, area.bottom, area.left + 4, area.bottom + 3, color, 1);
				canvas->DrawLine(area.left + 4, area.bottom + 3, area.right + 3, area.bottom + 3, color, 1);
				canvas->Unlock(0x8004);
			}

			float lotCenterX = (lotArea.left + lotArea.right) * 0.5f;
			float inverseScale = 1.0f / mScale;
			center.x = (int32_t)(lotCenterX * inverseScale);
			float lotCenterY = (lotArea.top + lotArea.bottom) * 0.5f;
			center.y = (int32_t)(lotCenterY * inverseScale);
			if (canvas->Lock(0x8001))
			{
				cRZRect box;
				box.left = center.x - 1;
				box.right = center.x + 2;
				// codegen-only: the two rows go through a small struct. The binary shows only the four values and their order, not the struct.
				cRowSpan_0047CF90 rows;
				rows.bottom = center.y + 2;
				rows.top = center.y - 1;
				box.bottom = rows.bottom;
				box.top = rows.top;
				canvas->Fill(color, box, &clip);
				canvas->Unlock(0x8001);
			}

			cRZPoint side;
			switch (item->frontSide)
			{
			default:
				LotToWindow_0047CF90(lotCenterX, lotArea.top, side.x, side.y);
				side.y++;
				break;
			case 3:
			{
				float inverse = 1.0f / mScale;
				side.x = (int32_t)(lotArea.left * inverse);
				side.y = (int32_t)(lotCenterY * inverse);
				side.x++;
				break;
			}
			case 2:
				LotToWindow_0047CF90(lotCenterX, lotArea.bottom, side.x, side.y);
				side.y--;
				break;
			case 1:
			{
				float inverse = 1.0f / mScale;
				side.x = (int32_t)(lotArea.right * inverse);
				side.y = (int32_t)(lotCenterY * inverse);
				side.x--;
				break;
			}
			}
			area.Set(side.x - 1, side.y - 1, side.x + 2, side.y + 2);
		}
		if (canvas->Lock(0x8001))
		{
			canvas->Fill(color, cRZRect(area), &clip);
			canvas->Unlock(0x8001);
		}

		if (item->showCross && canvas->Lock(0x8004))
		{
			int32_t left = center.x - 7;
			int32_t right = center.x + 7;
			canvas->DrawLine(left, center.y, right, center.y, color, 1);
			canvas->DrawLine(left, center.y, left + 3, center.y - 3, color, 1);
			canvas->DrawLine(left, center.y, left + 3, center.y + 3, color, 1);
			canvas->DrawLine(right - 3, center.y - 3, right, center.y, color, 1);
			canvas->DrawLine(right - 3, center.y + 3, right, center.y, color, 1);
			canvas->Unlock(0x8004);
		}

		if (item->height != 0.0f)
		{
			cRZString text;
			text.Sprintf("+%.1f", item->height);
			if (item->height < 0.0f)
				text[0] = '-';
			mFont->DrawTextLine(canvas, center.x, center.y, text.data(), text.size(), color, 0x8000000, 0, 0);
		}
	}
}
#pragma code_seg()
