#include "cGZPersistResourceKey.h"
#include "cISCResExemplar.h"
#include "cSC4PowerPoleOccupant.h"

// The connection points of the two kinds of poles. The third hex digit of the instance from the right tells how the pole stands.
extern char D649a[];
extern char D649b[];

#pragma code_seg(".text$00649B30")
void cSC4PowerPoleOccupant::InitConnectionPoints()
{
	cISCResExemplar *resExemplar = GetResExemplar();
	cGZPersistResourceKey key(0, 0, 0);
	resExemplar->GetKey(key);
	switch ((key.instance >> 8) & 0xf)
	{
	case 1:
	case 2:
		connectionPoints = reinterpret_cast<const cS3DVector3 *>(D649a);
		break;
	case 3:
	case 4:
		connectionPoints = reinterpret_cast<const cS3DVector3 *>(D649b);
		break;
	}
}
#pragma code_seg()
