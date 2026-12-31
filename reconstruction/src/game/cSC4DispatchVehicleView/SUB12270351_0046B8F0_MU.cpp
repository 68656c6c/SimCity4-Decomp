// cSC4DispatchVehicleView_0046B8F0::Update3DModelIndicator: colours the 3D arrow above a dispatched vehicle by the time that is left,
// places it above the vehicle and turns it a little.
#include <math.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#pragma intrinsic(sin, cos)
#include "cS3DVector3.h"
#include "cISC4Automaton.h"
#include "cISC4Occupant.h"
#include "cS3DTransform.h"

extern float DAT_00b21600_0046B8F0;                             // 0x00B21600, fill value of an unset vector component

// cS3DMatrix3 as in 0055E550, cS3DTransform as in 0058F720
// codegen-only: __forceinline on the two constructors and RotateY, taken over from there (cl leaves calls to the plain
// members there; plain forms tested here too: worse)
__forceinline void ClearPosition(cS3DTransform &transform)
{
	transform.changeFlags &= ~cS3DTransform::kTranslated;
	transform.changeCount++;
}

struct cModelDrawState_0046B8F0
{
	uint8_t flags;
	float red, green, blue, alpha;
};
class cISC4ModelInstance_0046B8F0
{
public:
	virtual void vfn_0x0_0046B8F0(); virtual void vfn_0x4_0046B8F0(); virtual void vfn_0x8_0046B8F0(); virtual void vfn_0xc_0046B8F0();
	virtual void vfn_0x10_0046B8F0(); virtual void vfn_0x14_0046B8F0(); virtual void vfn_0x18_0046B8F0(); virtual void vfn_0x1c_0046B8F0();
	virtual void vfn_0x20_0046B8F0(); virtual void vfn_0x24_0046B8F0(); virtual void vfn_0x28_0046B8F0(); virtual void vfn_0x2c_0046B8F0();
	virtual void Show(int visible, int);   // +0x30
	virtual void vfn_0x34_0046B8F0(); virtual void vfn_0x38_0046B8F0();
	virtual void GetDrawState(cModelDrawState_0046B8F0 &state);   // +0x3c
	virtual void SetDrawState(const cModelDrawState_0046B8F0 &state);   // +0x40
};
class cISC4Transformable_0046B8F0 : public cIGZUnknown
{
public:
	virtual void vfn_b_0xc_0046B8F0();
	virtual void vfn_b_0x10_0046B8F0(); virtual void vfn_b_0x14_0046B8F0(); virtual void vfn_b_0x18_0046B8F0(); virtual void vfn_b_0x1c_0046B8F0();
	virtual void vfn_b_0x20_0046B8F0();
	virtual void GetTransform(cS3DTransform &transform);   // +0x24
	virtual void SetTransform(const cS3DTransform &transform);   // +0x28
};
class cISC4AnimatedModel_0046B8F0 : public virtual cISC4Transformable_0046B8F0
{
public:
	virtual cISC4ModelInstance_0046B8F0 *GetInstance();   // +0x0
	virtual void vfn_0x4_0046B8F0(); virtual void vfn_0x8_0046B8F0(); virtual void vfn_0xc_0046B8F0(); virtual void vfn_0x10_0046B8F0();
	virtual void vfn_0x14_0046B8F0(); virtual void vfn_0x18_0046B8F0(); virtual void vfn_0x1c_0046B8F0();
	virtual void SetZoomAndRotation(int zoom, int rotation);   // +0x20
	virtual void vfn_0x24_0046B8F0(); virtual void vfn_0x28_0046B8F0(); virtual void vfn_0x2c_0046B8F0(); virtual void vfn_0x30_0046B8F0();
	virtual void vfn_0x34_0046B8F0(); virtual void vfn_0x38_0046B8F0();
	virtual void vfn_0x3c(int);   // +0x3c
	virtual void vfn_0x40_0046B8F0(); virtual void vfn_0x44_0046B8F0();
	virtual void SetAlpha(bool transparent, float alpha);   // +0x48
	virtual void vfn_0x4c_0046B8F0();
	virtual void SetVisible(int visible);   // +0x50
};

struct tPlayerDriveParams_0046B8F0
{
	char pad_0x00[0x5c];
	float timeLimit;                                      // +0x5c
};
class cISC4AutomataGroup_0046B8F0
{
public:
	tPlayerDriveParams_0046B8F0 *GetPlayerDriveParams();           // 0x0046B4A0
};
struct tAutomataState
{
	char pad_0x00[0x60];
	uint32_t timeLeft;                                    // +0x60
};

class cS3DModelProcessor_0046B8F0
{
public:
	void LightModel(int light, int);                      // 0x00803E10
};
class cSC4Camera_0046B8F0
{
public:
	void GetZoomAndRotation(int &zoom, int &rotation);    // 0x007F66A0
};
extern int DAT_00b43ddc_0046B8F0;
extern cSC4Camera_0046B8F0 *DAT_00b43dd8_0046B8F0;
extern float DAT_00b07f6c_0046B8F0;                                // degrees

struct cDispatchMarker_0046B8F0   // as in 0046F240, only the members used here
{
	char pad_0x00[8];
	cISC4Occupant *occupant;                              // +0x08
	char pad_0x0c[0xc8];
	float height;                                         // +0xd4
	char pad_0xd8[0x20];
	float alpha;                                          // +0xf8
	uint32_t flags;                                       // +0xfc
	cRZAutoRefCount<cISC4AnimatedModel_0046B8F0> model;            // +0x100
	char pad_0x104[8];
	cS3DModelProcessor_0046B8F0 *modelProcessor;                   // +0x10c

	bool ShowsTimeLeft() const { return (flags >> 9) & 1; }
};

class cSC4DispatchVehicleView_0046B8F0
{
public:
	void Update3DModelIndicator(int visible, cDispatchMarker_0046B8F0 *marker, int argument);
};

#pragma code_seg(".text$0046B8F0")
void cSC4DispatchVehicleView_0046B8F0::Update3DModelIndicator(int visible, cDispatchMarker_0046B8F0 *marker, int argument)
{
	if (!marker->occupant)
		return;
	if (!marker->model)
		return;
	cISC4ModelInstance_0046B8F0 *instance = marker->model->GetInstance();
	cISC4Automaton *automaton = 0;
	float timeLeft = 0.0f;
	if (marker->occupant->QueryInterface(0xa9b40f05, (void **)&automaton) && automaton)
	{
		tAutomataState *driveState = automaton->GetState();
		cISC4AutomataGroup_0046B8F0 *groupTemplate = reinterpret_cast<cISC4AutomataGroup_0046B8F0 *>(automaton->GetAutomataGroup());
		if (driveState && groupTemplate)
		{
			tPlayerDriveParams_0046B8F0 *params = groupTemplate->GetPlayerDriveParams();
			if (automaton->CheckAutomataFlag(0x8000000))
				timeLeft = 1.0f;
			else if (params && params->timeLimit != 0.0f)
				timeLeft = (float)driveState->timeLeft / params->timeLimit;
		}
	}
	if (marker->ShowsTimeLeft())
	{
		cModelDrawState_0046B8F0 state;
		cS3DVector3 color = cS3DVector3(0.921875f, 0.0546875f, 0.05859375f) * timeLeft
			+ cS3DVector3(0.12890625f, 0.89453125f, 0.09765625f) * (1.0f - timeLeft);
		instance->GetDrawState(state);
		state.red = color.x;
		state.green = color.y;
		state.blue = color.z;
		state.alpha = 1.0f;
		instance->SetDrawState(state);
	}
	if (marker->modelProcessor)
		marker->modelProcessor->LightModel(DAT_00b43ddc_0046B8F0, 0);

	cS3DVector3 position(DAT_00b21600_0046B8F0);
	marker->occupant->GetPosition(&position);
	int zoom, rotation;
	DAT_00b43dd8_0046B8F0->GetZoomAndRotation(zoom, rotation);
	marker->model->SetZoomAndRotation(zoom, rotation);
	position[1] += 10.0f;
	position[1] += (float)(marker->height * 0.5f);
	{
		cS3DTransform transform;
		marker->model->GetTransform(transform);
		ClearPosition(transform);
		transform.SetPosition(position);
		transform.RotateY(DAT_00b07f6c_0046B8F0 * 0.017453292f);
		marker->model->SetTransform(transform);
	}
	marker->model->SetAlpha(marker->alpha < 1.0f, marker->alpha);
	marker->model->vfn_0x3c(argument);
	marker->model->SetVisible(1);
	instance->Show(visible, 0);
	if (automaton)
		automaton->Release();
}
#pragma code_seg()
