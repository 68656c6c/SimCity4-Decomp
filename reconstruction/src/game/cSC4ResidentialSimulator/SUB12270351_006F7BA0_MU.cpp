#include "cIGZIStream.h"
#include "cSC4ResidentialSimulator.h"
// Reads the saved data of one budget department (006F7BA0). Member names are inferred from use;
// before version 5 (member +0x10: version 6) the fractions were saved as percentages.
bool __cdecl SC4ReadGZSerializable_006F7BA0(cIGZIStream &stream, uint32_t interfaceID, void **object, bool);   // 0x005D9730

#pragma code_seg(".text$006F7BA0")
bool cSC4ResidentialSimulator::ReadDepartmentData(cIGZIStream &stream, tDepartmentData &data, uint16_t version)
{
	float value;
	if (version >= 5)
	{
		stream.GetFloat32(value);
		data.defaultFunding = value;
		stream.GetFloat32(value);
		data.maximumFunding = value;
		stream.GetFloat32(value);
		data.strikeEfficiency = value;
	}
	else
	{
		stream.GetFloat32(value);
		data.defaultFunding = value * 0.01f;
		stream.GetFloat32(value);
		data.maximumFunding = value * 0.01f;
		stream.GetFloat32(value);
		data.strikeEfficiency = value * 0.01f;
	}
	stream.GetSint32(data.strikeLength);
	if (version >= 6)
	{
		stream.GetFloat32(value);
		data.minimumStaffGrade = value;
	}
	else
	{
		stream.GetFloat32(value);
		data.minimumStaffGrade = value * 0.01f;
	}
	stream.GetUint8(reinterpret_cast<uint8_t &>(data.isOnStrike));
	stream.GetSint32(data.strikeStart);
	SC4ReadGZSerializable_006F7BA0(stream, 0x223e2b67, reinterpret_cast<void **>(&data.budgets[0]), false);
	SC4ReadGZSerializable_006F7BA0(stream, 0x223e2b67, reinterpret_cast<void **>(&data.budgets[1]), false);
	if (version >= 5)
	{
		stream.GetFloat32(value);
		data.minimumFunding = value;
	}
	else
	{
		stream.GetFloat32(value);
		data.minimumFunding = value * 0.01f;
	}
	stream.GetFloat32(data.field_0x58);
	stream.GetUint32(data.messageType);
	return true;
}
#pragma code_seg()
