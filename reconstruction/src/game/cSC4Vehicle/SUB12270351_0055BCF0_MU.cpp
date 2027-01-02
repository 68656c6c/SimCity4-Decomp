#include "cIGZIStream.h"
#include "cSC4Vehicle.h"

extern float DAT_00b22978_0055BCF0;    // fill value of an unset vector component

cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector);   // 0x005DA550

struct cPathCell_0055BCF0 { int32_t x, z; };

#pragma code_seg(".text$0055BCF0")
bool cSC4Vehicle::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	bool ok = cSC4TrafficAutomaton::Read(stream);
	if (ok)
	{
		// The saved path history is read but not kept.
		uint32_t count;
		stream.GetUint32(count);
		for (uint32_t i = 0; i < count; ++i)
		{
			tPathNode node;
			cPathCell_0055BCF0 cell;
			stream.GetUint32(node.pathKey);
			stream.GetSint32(cell.x);
			stream.GetSint32(cell.z);
		}
		uint32_t unusedValue = 0;
		cS3DVector3 unusedPosition(DAT_00b22978_0055BCF0);
		stream.GetUint32(unusedValue);
		stream >> pathPosition;
		stream >> unusedPosition;
		stream.GetFloat32(pathDistance);
	}
	return ok;
}
#pragma code_seg()
