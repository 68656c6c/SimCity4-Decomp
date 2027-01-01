// cSC4PropOccupantAutomataController_005EFF60::Init (005EFF60): reads the size and the controller template of a prop from its
// properties (names from the class tables; members named after their offset are inferred).
// SetSize 0x005ED220 stands inside the class with its real body: only then does cl know that the callee cannot
// reach the property values through the address of `size` and loads all three before it stores them (4 rows without it).
#include <string>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cISC4AutomataController.h"
#include "cISC4PropOccupant.h"
#include "cSC4Occupant.h"

extern float DAT_00b231a0_005EFF60;                                 // fill value of an unset vector component

bool GetPropertyValue_005EFF60(cISCPropertyHolder *properties, uint32_t id, std::vector<float> &values);   // 0x005FFCC0
bool GetPropertyValue_005EFF60(cISCPropertyHolder *properties, uint32_t id, cRZString &value);             // 0x005FD570

class cIPropOccupantPart_005EFF60 { public: virtual void vfn_part_005EFF60(); };

class cSC4PropOccupant_005EFF60 : public cISC4PropOccupant, public cIPropOccupantPart_005EFF60, public cSC4Occupant
{
public:
	void SetSize(const cS3DVector3 &size)                  // 0x005ED220
	{
		cS3DVector3 position(DAT_00b231a0_005EFF60, DAT_00b231a0_005EFF60, DAT_00b231a0_005EFF60);
		GetPosition(&position);
		mBoundsMin.x = 0.0f;
		mBoundsMin.y = 0.0f;
		mBoundsMin.z = 0.0f;
		mSize = size;
		SetPosition(&position);
	}
protected:
	cS3DVector3 mBoundsMin;                                // +0x3c
	cS3DVector3 mSize;                                     // +0x48
	int pad_0x54[5];
};

class cISC4PropOccupantAutomataController_005EFF60 : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant_005EFF60();
	virtual cISC4PropOccupant *AsPropOccupant_005EFF60();
	virtual bool SetControllerTemplate_005EFF60(const char *name);  // +0x14
	virtual bool ActivateController_005EFF60(bool active);
};

class cSC4PropOccupantAutomataController_005EFF60 : public cISC4PropOccupantAutomataController_005EFF60, public cSC4PropOccupant_005EFF60
{
public:
	virtual bool Init();
private:
	cRZAutoRefCount<cISC4AutomataController> mController;  // +0x6c
	cRZString mTemplateName;                               // +0x70
	bool mHasController;                                   // +0x84
};

#pragma code_seg(".text$005EFF60")
bool cSC4PropOccupantAutomataController_005EFF60::Init()
{
	if (!IsInitialized())
	{
		cISCPropertyHolder *properties = AsPropertyHolder();
		std::vector<float> values;
		cS3DVector3 size(16.0f, 16.0f, 16.0f);
		if (GetPropertyValue_005EFF60(properties, 0x27812810, values))
		{
			size.x = values[0];
			size.y = values[1];
			size.z = values[2];
		}
		SetSize(size);
		cRZString templateName;
		if (!GetPropertyValue_005EFF60(properties, 0xc98204b8, templateName))
			GetPropertyValue_005EFF60(properties, 0x20, templateName);
		if (!templateName.empty())
		{
			SetControllerTemplate_005EFF60(templateName.c_str());
			mHasController = true;
		}
		if (!IsInitialized())
			cSC4Occupant::Init();
		if (mHasController && mController && (occupantFlags & 2))
			mController->Activate(true);
	}
	return true;
}
#pragma code_seg()
