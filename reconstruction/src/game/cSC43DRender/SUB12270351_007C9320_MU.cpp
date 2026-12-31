#include <vector>
#include "cS3DVector3.h"

// class and member names other than ChangeModel are inferred; layouts follow 0x007C9600, 0x007C2E50 and 0x007C3AD0
struct ElementFlags_007C9320
{
	unsigned short low : 3;
	unsigned short visible : 1;
	unsigned short pending : 1;
	unsigned short mid : 2;
	unsigned short transparent : 1;
	unsigned short high : 8;
};
struct GridElement_007C9320 { int pad_0x00; unsigned short pad_0x04; ElementFlags_007C9320 flags; };

struct Box3_007C9320
{
	cS3DVector3 min, max;
	// empty box, as in 0x007C9600
	Box3_007C9320() { min.x = 1.0f; min.y = 1.0f; min.z = 1.0f; max.x = 0.0f; max.y = 0.0f; max.z = 0.0f; }
};

struct ModelDescription_007C9320 { char pad_0x00; char transparent; char pad_0x02[18]; };
struct ChangeData_007C9320 { int data[4]; };

struct cIS3DModelInstance_007C9320
{
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual GridElement_007C9320 *GetElement();                                  // +0x14
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual ModelDescription_007C9320 *GetDescription(ModelDescription_007C9320 *out);    // +0x3C
};

struct ModelChange_007C9320
{
	cIS3DModelInstance_007C9320 *model;
	char type;
	char pad_0x05;
	ChangeData_007C9320 data;        // +0x08
	Box3_007C9320 box;               // +0x18
	ModelChange_007C9320(cIS3DModelInstance_007C9320 *model, char type, char unknown, const ChangeData_007C9320 *data, const Box3_007C9320 *box);   // 0x007C2E50
	ModelChange_007C9320(const ModelChange_007C9320 &other);                                                                     // 0x007C3AD0
};
namespace std { template <> void vector<ModelChange_007C9320>::push_back(const ModelChange_007C9320 &change); }                   // 0x007C6FE0

struct QuadGrid_007C9320 { void FUN_005f2d40(GridElement_007C9320 *element, int change); };

class cSC43DRender_007C9320
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual bool MoveModel_007C9320(cIS3DModelInstance_007C9320 *model);                // +0x78
	bool ChangeModel(cIS3DModelInstance_007C9320 *model, int change);

private:
	void FUN_007c7310_007C9320(int reason);
	char pad_0x004[0x11C];
	QuadGrid_007C9320 *mGrid;                        // +0x120
	char pad_0x124[0xA0];
	std::vector<ModelChange_007C9320> mChanges;      // +0x1C4
};

#pragma code_seg(".text$007C9320")
bool cSC43DRender_007C9320::ChangeModel(cIS3DModelInstance_007C9320 *model, int change)
{
	bool result = false;
	if (change == 4)
		return MoveModel_007C9320(model);

	model->AddRef();
	GridElement_007C9320 *element = model->GetElement();
	if (element)
	{
		if (change == 1)
		{
			ModelDescription_007C9320 description;
			if (model->GetDescription(&description)->transparent)
			{
				element->flags.transparent = 1;
				mGrid->FUN_005f2d40(element, 1);
			}
			else
				element->flags.transparent = 0;
		}
		else if (element->flags.visible || change == 5)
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
			ChangeData_007C9320 data;    // passed on without being set, as in the binary
			Box3_007C9320 box;
			ModelChange_007C9320 entry(model, type, 0, &data, &box);
			model->AddRef();
			element->flags.pending = 1;
			mChanges.push_back(entry);
			if (mChanges.size() == 200)
				FUN_007c7310_007C9320(4);
		}
		result = true;
	}
	model->Release();
	return result;
}
#pragma code_seg()
