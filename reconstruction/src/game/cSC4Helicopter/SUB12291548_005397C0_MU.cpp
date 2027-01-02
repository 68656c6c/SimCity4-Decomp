// Moves a helicopter by one frame: the share of the start phase that is left, the change of its state,
// then engine power, rotation and position.
#include "cSC4Helicopter.h"

template <class T> inline const T &Min_005397C0(const T &a, const T &b) { return a < b ? a : b; }
struct cFrameState_005397C0             // only constructed here
{
	cFrameState_005397C0();                       // 0x00536560
	char data[0x50];
};
#pragma code_seg(".text$005397C0")
void cSC4Helicopter::NextFrame(HELI_DATA *data, float elapsed)
{
	HELI_TYPE_DATA *type = data->type;
	cFrameState_005397C0 state;
	float total = (float)(type->field_0x04 * 120 + type->field_0x08 + 30);
	const int &count = Min_005397C0(type->field_0x04, 2);
	float done = (float)((float)(count * 120 + data->field_0x1bc));   // (the second cast was found by trying)
	data->field_0x1c8 = (total - done) / total;
	data->field_0x1b4 = 0;
	data->field_0x14c = 0;
	data->field_0x1b8 = 0;
	if (data->flags & 1)
	{
		cS3DVector3 &place = data->nodes[1]->position;
		position = cS3DVector3(place.x * 0.3f, place.y * 0.3f, place.z * 0.3f);
		float altitude = GetAltitude(position);
		if (data->state == 5)
		{
			if (altitude > position.y)
			{
				data->state = 6;
				data->field_0x16c = 0;
			}
		}
		if (data->state == 6)
			return;
		if (data->field_0xc0 < 0 && data->state != 5)
		{
			data->state = 5;
			data->field_0x168 = 0.8f;
		}
	}
	else
	{
		if (data->field_0xc0 < 0)
		{
			if (data->state == 6)
				return;
			data->state = 6;
			data->field_0x16c = 0;
		}
		if (data->state == 6)
			return;
	}
	CalculateEnginePower(data, elapsed);
	YawPitchRollSlideReal(data, elapsed);
	MoveXZReal(data, elapsed);
	MoveYReal(data, elapsed);
	float &currentX = data->currentX;
	float &currentZ = data->currentZ;
	currentX = data->nodes[1]->position.x;
	currentZ = data->nodes[1]->position.z;
	if (currentX != data->lastX || currentZ != data->lastZ)
	{
		data->lastX = currentX;
		data->lastZ = currentZ;
	}
	if (data->state == 1)
		data->flightTime = elapsed + data->flightTime;
}
#pragma code_seg()
