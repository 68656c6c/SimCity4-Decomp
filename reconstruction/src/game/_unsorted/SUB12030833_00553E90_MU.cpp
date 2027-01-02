#include "SC4LoadSave.h"
#include "cIGZIStream.h"
#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$00553E90")
bool cSC4TrafficEffectManager::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 1)
		return false;
	uint32_t count;
	stream.GetUint32(count);
	for (uint32_t i = 0; i < count; i++)
	{
		cSC4TrafficEffect effect;
		stream.GetSint32(effect.x);
		stream.GetSint32(effect.z);
		stream.GetUint32(reinterpret_cast<uint32_t &>(effect.radius));
		stream.GetSint32(effect.closedCells.left);
		stream.GetSint32(effect.closedCells.top);
		stream.GetSint32(effect.closedCells.right);
		stream.GetSint32(effect.closedCells.bottom);
		stream.GetSint32(effect.cells.left);
		stream.GetSint32(effect.cells.top);
		stream.GetSint32(effect.cells.right);
		stream.GetSint32(effect.cells.bottom);
		SC4ReadGZSerializable(stream, 0x26bb767e, effect.occupant.AsPPVoid(), false);   // cISC4Occupant
		stream >> effect.hasControllers;
		stream.GetUint32(effect.timeLeft);
		effects.push_back(effect);
	}
	return !stream.GetError();
}
#pragma code_seg()
