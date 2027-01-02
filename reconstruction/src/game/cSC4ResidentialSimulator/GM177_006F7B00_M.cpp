#include "cIGZOStream.h"
#include "cISC4DepartmentBudget.h"
#include "cSC4ResidentialSimulator.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006F7B00")
bool cSC4ResidentialSimulator::WriteDepartmentData(cIGZOStream &stream, const tDepartmentData &data) const
{
	stream.SetFloat32(data.defaultFunding);
	stream.SetFloat32(data.maximumFunding);
	stream.SetFloat32(data.strikeEfficiency);
	stream.SetSint32(data.strikeLength);
	stream.SetFloat32(data.minimumStaffGrade);
	stream.SetUint8(data.isOnStrike);
	stream.SetSint32(data.strikeStart);
	SC4WriteGZSerializable(stream, data.budgets[0]);
	SC4WriteGZSerializable(stream, data.budgets[1]);
	stream.SetFloat32(data.minimumFunding);
	stream.SetFloat32(data.field_0x58);
	stream.SetUint32(data.messageType);
	return true;
}
#pragma code_seg()
