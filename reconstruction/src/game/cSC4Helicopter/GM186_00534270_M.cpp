#include "cSC4Helicopter.h"

struct G186Q_00534270
{
	char pad_0x00[8];
	float maxSpeed;                               // +0x08
	char pad_0x0c[0x54];
	float pitchRate;                              // +0x60
	float rollRate;                               // +0x64
	float liftRate;                               // +0x68
	char pad_0x6c[8];
	float reverseFactor;                          // +0x74
};
struct G186R_00534270 { G186Q_00534270 *Get_0046b4a0(); };
// the group of the automaton: its player drive parameters, or the properties that they are loaded from
struct G186P_00534270
{
	char pad_0x00[0xc];
	G186R_00534270 *properties;                   // +0x0c
	char pad_0x10[0x54];
	G186Q_00534270 *parameters;                   // +0x64
};
extern const float DAT_00a81054;   // 0.0f, a value that is not set
extern const float DAT_00a98f30;

#pragma code_seg(".text$00534270")
void cSC4Helicopter::LoadPlayerDriveParameters(HELI_TYPE_DATA *type)
{
	G186P_00534270 *group = reinterpret_cast<G186P_00534270 *>(GetAutomataGroup());
	if (group)
	{
		G186Q_00534270 *parameters = group->parameters;
		if (!parameters)
		{
			G186R_00534270 *properties = group->properties;
			if (!properties)
				return;
			parameters = properties->Get_0046b4a0();
			if (!parameters)
				return;
		}
		float speed = parameters->maxSpeed;
		speed = speed * 1000.0f;
		speed = speed * DAT_00a98f30;
		type->maxSpeed = (speed != DAT_00a81054) ? speed : type->maxHeadingRate;   // the program does read +0x20 here
		{ float value = parameters->pitchRate; pitchRate = (value != DAT_00a81054) ? value : pitchRate; }
		{ float value = parameters->rollRate; rollRate = (value != DAT_00a81054) ? value : rollRate; }
		{ float value = parameters->liftRate; liftRate = (value != DAT_00a81054) ? value : liftRate; }
		{ float value = parameters->reverseFactor; reverseFactor = (value != DAT_00a81054) ? value : reverseFactor; }
	}
}
#pragma code_seg()
