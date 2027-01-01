// cSC43DRender (007C7370): collects the models of the visible part of the model grid, sorts them front to back and draws them.
#include <vector>
#include "cS3DVector3.h"
#include "SC4DrawContext.h"
#include "SC4QuadGridQuadrant.h"
#include "cIS3DModelInstance.h"
#include "SC4QuadGrid.h"
#include "cSC43DRender.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)

// 0x007C2EB0, integrated; visible: the original keeps the depth in a register past a store through the
// end pointer of the list, so cl knew that Set does not keep the address of the key (not byte-verified here)
inline void cSC4ModelSortElement::Set(SC4QuadGridElement *element, const cDepthPlane &plane)
{
	model = element->model;
	cS3DVector3 sum = element->boundsMin + element->boundsMax;
	cS3DVector3 center = sum * 0.5f;
	cS3DVector3 size = element->boundsMax - element->boundsMin;
	float extentX = (float)fabs(size.x * plane.x);
	float extentY = (float)fabs(size.y * plane.y);
	float depth = (extentY + extentX + (float)fabs(size.z * plane.z)) * 0.5f
		+ center.y * plane.y + center.x * plane.x + center.z * plane.z + plane.offset;
	float bits = depth * 65535.0f + 12582912.0f;
	this->depth = *(int *)&bits + 0xb4c00000;
}

void GetViewDepthPlane_007C7370(cDepthPlane &plane, SC4ViewUtilities *view);   // 0x007C2F80
void SortFrontToBack_007C7370(cSC4ModelSortElement *keys, int count);                  // 0x007C56D0

#pragma code_seg(".text$007C7370")
void cSC43DRender::DrawStaticView()
{
	drawContext->field_0x50 = 1;
	SC4Rect<float> rect;
	GetVisibleContainerRect(rect, 1);
	cDepthPlane plane;
	GetViewDepthPlane_007C7370(plane, viewUtilities);
	drawLists[0].clear();
	drawLists[1].clear();

	SC4QuadGrid *grid = quadGrid;
	if (grid)
	{
		int left, top, right, bottom;
		grid->GetQuadrantsOfScreenRect(rect, left, top, right, bottom);
		// computed and stored before the loops by the original (0x007C7451, 0x007C745C)
		const int secondColumn = left + 1;
		const int secondRow = top + 1;
		for (int x = left; x <= right; ++x)
		{
			for (int y = top; y <= bottom; ++y)
			{
				SC4QuadGridQuadrant &cell = grid->columns[x].first[y];
				std::vector<SC4QuadGridElement *>::iterator it = cell.mElements.begin();
				std::vector<SC4QuadGridElement *>::iterator end = cell.mElements.end();
				for (; it != end; ++it)
				{
					SC4QuadGridElement *element = *it;
					// an element that covers several cells is taken in the first one that is visited
					if ((element->flags & SC4QuadGridElement::kInStaticView)
						&& (((x - element->column - 1) | (x - secondColumn)) & ((y - element->row - 1) | (y - secondRow))) < 0)
					{
						cSC4ModelSortElement key;
						key.Set(element, plane);
						uint32_t bias;
						element->model->GetSortValue(bias);
						key.depth = (bias << 16) + ((bias & 0xffff0000) + key.depth);
						drawLists[0].push_back(key);
					}
				}
			}
		}
	}

	int count = drawLists[0].size();
	if (count != 0)
		SortFrontToBack_007C7370(drawLists[0].begin(), count);

	// draw the models again and again until none asks for another pass, 12 passes at most
	drawContext->pass = 0;
	int current = 0;
	do
	{
		for (int i = 0; i < count; ++i)
		{
			cSC4ModelSortElement &key = drawLists[current][i];
			if (key.model->Draw(drawContext, false) == 2)
				drawLists[1 - current].push_back(key);
		}
		drawLists[current].clear();
		current = 1 - current;
		count = drawLists[current].size();
		++drawContext->pass;
	}
	while (count != 0 && drawContext->pass < 12);
}
#pragma code_seg()
