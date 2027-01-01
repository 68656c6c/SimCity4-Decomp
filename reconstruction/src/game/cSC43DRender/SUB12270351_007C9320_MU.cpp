#include <vector>
#include "cS3DVector3.h"
#include "cIS3DModelInstance.h"
#include "SC4QuadGrid.h"
#include "cSC43DRender.h"

// class and member names other than ChangeModel are inferred; layouts follow 0x007C9600, 0x007C2E50 and 0x007C3AD0
struct ElementFlags_007C9320
{
	unsigned short low : 3;
	unsigned short inStaticView : 1;
	unsigned short pending : 1;
	unsigned short mid : 2;
	unsigned short transparent : 1;
	unsigned short high : 8;
};

namespace std { template <> void vector<cSC43DRender::ModelChange>::push_back(const cSC43DRender::ModelChange &change); }                   // 0x007C6FE0

inline ElementFlags_007C9320 &FlagBits(SC4QuadGridElement *element) { return reinterpret_cast<ElementFlags_007C9320 &>(element->flags); }

#pragma code_seg(".text$007C9320")
bool cSC43DRender::ChangeModel(cIS3DModelInstance *model, int change)
{
	bool result = false;
	if (change == 4)
		return MoveModel(model);

	model->AddRef();
	SC4QuadGridElement *element = (SC4QuadGridElement *)model->GetCustomData();
	if (element)
	{
		if (change == 1)
		{
			if (model->GetDrawAttributes().transparent)
			{
				FlagBits(element).transparent = 1;
				quadGrid->SetQuadrantFlagsForElement(element, 1);
			}
			else
				FlagBits(element).transparent = 0;
		}
		else if (FlagBits(element).inStaticView || change == 5)
		{
			int type;
			switch (change)
			{
			case 3: type = 4; break;
			case 4: type = 2; break;
			case 2: type = 3; break;
			case 5: type = 5; break;
			default: type = 5; break;
			}
			ModelChange::Data data;    // passed on without being set, as in the binary
			Box box;
			ModelChange entry(model, type, 0, &data, &box);
			model->AddRef();
			FlagBits(element).pending = 1;
			modelChanges.push_back(entry);
			if (modelChanges.size() == 200)
				DoFullViewUpdate(4);
		}
		result = true;
	}
	model->Release();
	return result;
}
#pragma code_seg()
