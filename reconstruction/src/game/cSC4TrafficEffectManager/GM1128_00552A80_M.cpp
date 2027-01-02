#include "SC4LoadSave.h"
#include "cIGZOStream.h"
#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$00552A80")
bool cSC4TrafficEffectManager::Write(cIGZOStream &stream) const
{
	stream.SetUint16(1);   // the version
	stream.SetUint32(effects.size());
	for (std::list<cSC4TrafficEffect>::const_iterator it = effects.begin(); it != effects.end(); ++it)
	{
		stream.SetSint32(it->x);
		stream.SetSint32(it->z);
		stream.SetUint32(it->radius);
		stream.SetSint32(it->closedCells.left);
		stream.SetSint32(it->closedCells.top);
		stream.SetSint32(it->closedCells.right);
		stream.SetSint32(it->closedCells.bottom);
		stream.SetSint32(it->cells.left);
		stream.SetSint32(it->cells.top);
		stream.SetSint32(it->cells.right);
		stream.SetSint32(it->cells.bottom);
		SC4WriteGZSerializable(stream, it->occupant);
		stream << it->hasControllers;
		stream.SetUint32(it->timeLeft);
	}
	return !stream.GetError();
}
#pragma code_seg()
