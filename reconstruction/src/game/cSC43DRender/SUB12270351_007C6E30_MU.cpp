#include <vector>
#include "cIS3DModelInstance.h"
struct sModelInfo_007C6E30
{
	char pad_0x00[6];
	unsigned short flags;                                 // +0x06
};
struct sPendingModel_007C6E30                                       // 48 bytes
{
	cIS3DModelInstance *model;
	int field_0x04[11];
};
class cSC43DRender_007C6E30
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70_007C6E30();
	virtual void RemoveModel_007C6E30(cIS3DModelInstance *model);           // +0x74
	void ReleasePendingModels();                                         // 0x007C6E30
private:
	char pad_0x04[0x1c0];
	std::vector<sPendingModel_007C6E30> mPending;                   // +0x1c4
	bool mReleasingModels;                                       // +0x1d0
};

#pragma code_seg(".text$007C6E30")
void cSC43DRender_007C6E30::ReleasePendingModels()
{
	if (!mReleasingModels)
	{
		mReleasingModels = true;
		std::vector<sPendingModel_007C6E30>::iterator it = mPending.begin();
		while (it != mPending.end())
		{
			if (it->model)
			{
				sModelInfo_007C6E30 *info = reinterpret_cast<sModelInfo_007C6E30 *>(it->model->GetCustomData());
				if (info)
				{
					info->flags &= ~0x18;
					cIS3DModelInstance *model = it->model;
					it->model = 0;
					RemoveModel_007C6E30(model);
					it->model = model;
				}
				it->model->Release();
			}
			++it;
		}
		mPending.clear();
		mReleasingModels = false;
	}
}
#pragma code_seg()
