// cSC43DRender (007C7830): collects the models of the visible part of the model grid and draws them.
#include <vector>
#include "cS3DVector3.h"
#include "SC4DrawContext.h"
#include "SC4QuadGridQuadrant.h"
#include "cIS3DModelInstance.h"
#include "SC4QuadGrid.h"
#include "cSC43DRender.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)

void GetViewDepthPlane(cDepthPlane &plane, SC4ViewUtilities *view);   // 0x007C2F80
void SortBackToFront(cSC4ModelSortElement *keys, int count);                  // 0x007C5710
void SortFrontToBack(cSC4ModelSortElement *keys, int count);                  // 0x007C56D0

#pragma code_seg(".text$007C2EB0")
// integrated (SUB12141141_007C2EB0_MU.cpp); its body stands in front of the caller, so cl knows that it does not keep the address of the key
void cSC4ModelSortElement::Set(SC4QuadGridElement *element, const cDepthPlane &plane)
{
	model = element->model;
	cS3DVector3 center = (element->boundsMin + element->boundsMax) * 0.5f;
	cS3DVector3 size = element->boundsMax - element->boundsMin;
	float extentX = (float)fabs(size.x * plane.x);
	float extentY = (float)fabs(size.y * plane.y);
	float depth = (extentX + extentY + (float)fabs(size.z * plane.z)) * 0.5f;
	depth += center.y * plane.y;
	depth += center.x * plane.x;
	depth += center.z * plane.z;
	depth += plane.offset;
	float bits = depth * 65535.0f + 12582912.0f;
	this->depth = *(int *)&bits + 0xb4c00000;
}

#pragma code_seg(".text$007C7830")
void cSC43DRender::DrawDynamicView()
{
	drawContext->field_0x50 = 4;
	drawLists[0].clear();
	drawLists[1].clear();
	drawLists[2].clear();

	SC4Rect<float> rect;
	GetVisibleContainerRect(rect, 2);
	cDepthPlane plane;
	GetViewDepthPlane(plane, viewUtilities);
	overlayElements.clear();

	SC4QuadGrid *grid = quadGrid;
	if (grid)
	{
		int left, top, right, bottom;
		grid->GetQuadrantsOfScreenRect(rect, left, top, right, bottom);
		// kept in their own registers and slots by the original (0x007C7968..0x007C7976)
		const int secondColumn = left + 1;
		const int secondRow = top + 1;
		for (int x = left; x <= right; ++x)
		{
			for (int y = top; y <= bottom; ++y)
			{
				SC4QuadGridQuadrant &cell = grid->columns[x].first[y];
				if (!cell.mElements.empty() && (cell.mFlags & 1))
				{
					uint32_t cellFlags = cell.mFlags & ~1;
					std::vector<SC4QuadGridElement *>::iterator end = cell.mElements.end();
					for (std::vector<SC4QuadGridElement *>::iterator it = cell.mElements.begin(); it != end; ++it)
					{
						SC4QuadGridElement *element = *it;
						uint16_t flags = element->flags;   // unsigned on purpose: with the signedness of the member, two reloads at 0x007C7B78 change places
						if ((flags & SC4QuadGridElement::kInStaticView) && !(flags & SC4QuadGridElement::kOverlay))
							continue;
						// an element that covers several cells is taken in the first one that is visited
						if ((((x - element->column - 1) | (x - secondColumn)) & ((y - element->row - 1) | (y - secondRow))) < 0)
						{
							if (!(flags & SC4QuadGridElement::kInStaticView))
							{
								cSC4ModelSortElement key;
								if (flags & SC4QuadGridElement::kDrawLast)
								{
									key.Set(element, plane);
									drawLists[2].push_back(key);
								}
								else if (flags & SC4QuadGridElement::kDrawSecond)
								{
									key.Set(element, plane);
									drawLists[1].push_back(key);
								}
								else
								{
									key.Set(element, plane);
									uint32_t bias;
									element->model->GetSortValue(bias);
									key.depth = (bias << 16) + ((bias & 0xffff0000) + key.depth);
									drawLists[0].push_back(key);
								}
							}
							if (element->flags & SC4QuadGridElement::kOverlay)
								overlayElements.push_back(element);
						}
						cellFlags |= 1;
					}
					cell.mFlags = cellFlags;
				}
			}
		}
	}

	int count = drawLists[2].size();
	if (count != 0)
		SortBackToFront(drawLists[2].begin(), count);
	count = drawLists[1].size();
	if (count != 0)
		SortBackToFront(drawLists[1].begin(), count);
	count = drawLists[0].size();
	if (count != 0)
		SortFrontToBack(drawLists[0].begin(), count);

	// draw each list again and again until no model asks for another pass, 12 passes at most
	drawContext->pass = 0;
	for (int i = 0; i < 3; ++i)
	{
		std::vector<cSC4ModelSortElement> &list = drawLists[i];
		if (!list.empty())
		{
			cSC4ModelSortElement *first = &list[0];
			cSC4ModelSortElement *last = first + list.size();
			do
			{
				cSC4ModelSortElement *kept = first;
				for (cSC4ModelSortElement *key = first; key < last; ++key)
				{
					if (key->model->Draw(drawContext, false) == 2)
						*kept++ = *key;
				}
				++drawContext->pass;
				last = kept;
				if (drawContext->pass >= 12)
					goto drawOverlays;
			}
			while (first < last);
			list.clear();
		}
	}

drawOverlays:
	if (!overlayElements.empty())
	{
		drawContext->pass = 0;
		drawContext->SetDepthOffset(4);
		for (int i = 0, count = overlayElements.size(); i < count; ++i)
			overlayElements[i]->model->Draw(drawContext, true);
		drawContext->SetDepthOffset(0);
	}
}
#pragma code_seg()
