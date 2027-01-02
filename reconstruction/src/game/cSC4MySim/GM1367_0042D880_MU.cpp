#include "cISC4View3DWin.h"
#include "cSC4MySim.h"

// cSC4MySimInputControlChangeHouse, the tool with which the player chooses the residence of a Sim: 0x4C bytes, no shared header yet
class cChooseResidenceTool_0042D880 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	cChooseResidenceTool_0042D880();   // 0x00439FC0
	bool Init(cSC4MySim *sim);                     // 0x0043A730
	char pad_0x04[0x4c - 0x04];
};

extern cISC4View3DWin *gView3DWin;   // 0x00B43DC4

// 0x00425150. The program has it expanded in MoveIn.
inline void cSC4MySim::CancelViewInput()
{
	if (gView3DWin)
	{
		if (!mspViewInputControl)
			return;
		if (gView3DWin->GetCurrentViewInputControl() == mspViewInputControl)
			gView3DWin->RemoveCurrentViewInputControl(false);
	}
	mspViewInputControl = 0;
}

#pragma code_seg(".text$0042D880")
void cSC4MySim::MoveIn(uint8_t slot, cIGZString &name, bool isMale, int32_t sign, cRZString &bio, uint32_t bitmapIID, cRZString &bitmapFilePath)
{
	mSlot = slot;
	mPersonalName.Copy(name);
	mIsMale = isMale;
	mSign = sign;
	mBitmapID = bitmapIID;
	if (!bitmapIID)
		mBitmapFile = bitmapFilePath;
	mBio = bio;
	mBirthMonth = (uint8_t)(mMonth % 12);
	mGeneration = 1;
	CancelViewInput();
	cChooseResidenceTool_0042D880 *tool = new cChooseResidenceTool_0042D880;
	if (tool->Init(this))
	{
		mspViewInputControl = (cISC4ViewInputControl *)tool;
		gView3DWin->SetCurrentViewInputControl(mspViewInputControl, 2);
	}
	mDispatchDay = 0;
	ShowLocation();
}
#pragma code_seg()
