#include "cSC4Helicopter.h"

// the group of the automaton: its drive parameters, or the properties that they are loaded from
struct G178_D_005340A0
{
	char pad_0x00[0xc];
	void *properties;                             // +0x0c
	char pad_0x10[0x50];
	float *parameters;                            // +0x60
};
struct G178_Q_005340A0 { float *Get(); };
extern const float DAT_00a81054;   // 0.0f, a value that is not set
extern const float DAT_00a98f30;

// The angles of the parameters are in radians.
#pragma code_seg(".text$005340A0")
void cSC4Helicopter::LoadDriveParameters(HELI_TYPE_DATA *type)
{
	G178_D_005340A0 *group = reinterpret_cast<G178_D_005340A0 *>(GetAutomataGroup());
	if (!group) return;
	float *values = group->parameters;
	if (!values) {
		if (!group->properties) return;
		values = ((G178_Q_005340A0 *)group->properties)->Get();
		if (!values) return;
	}
	float value;
	value = values[0];
	if (value == DAT_00a81054) value = type->mass;
	type->mass = value;
	value = values[1];
	if (value == DAT_00a81054) value = type->power;
	type->power = value;
	value = values[2];
	if (value == DAT_00a81054) value = type->sideDamping;
	type->sideDamping = value;
	value = values[3] * 1000.0f; value *= DAT_00a98f30;
	if (value == DAT_00a81054) value = type->maxSpeed;
	type->maxSpeed = value;
	value = values[4];
	if (value == DAT_00a81054) value = type->dragFactor;
	type->dragFactor = value;
	value = values[5];
	if (value == DAT_00a81054) value = type->turnDrag;
	type->turnDrag = value;
	value = values[6] * 572.9578f;
	if (value == DAT_00a81054) value = type->maxRoll;
	type->maxRoll = value;
	value = values[7] * 572.9578f;
	if (value == DAT_00a81054) value = type->maxRollRate;
	type->maxRollRate = value;
	value = values[8] * 572.9578f;
	if (value == DAT_00a81054) value = type->maxPitch;
	type->maxPitch = value;
	value = values[9] * 572.9578f;
	if (value == DAT_00a81054) value = type->maxPitchRate;
	type->maxPitchRate = value;
	value = values[10] * 572.9578f;
	if (value == DAT_00a81054) value = type->maxHeadingRate;
	type->maxHeadingRate = value;
	value = values[11];
	if (value == DAT_00a81054) value = type->shownRoll;
	type->shownRoll = value;
	value = values[12];
	if (value == DAT_00a81054) value = type->shownPitch;
	type->shownPitch = value;
}
#pragma code_seg()
