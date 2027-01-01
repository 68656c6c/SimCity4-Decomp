#include "cIGZOStream.h"
#include "cSC4ResidentialSimulator.h"

bool SC4WriteGZSerializable_006F8C40(cIGZOStream &stream, const cIGZUnknown *object);   // 0x005D99A0
bool WriteRef_006F8C40(cIGZOStream &stream, const cISC4ResidentialSimulator::tOccupantList &occupants);   // 0x005DAFF0
cIGZOStream &WriteD2_006F8C40(cIGZOStream &stream, const ScanningIterator &iterator);   // 0x005DA480
cIGZOStream &WriteU8_006F8C40(cIGZOStream &stream, bool value);   // 0x005D9FD0

#pragma code_seg(".text$006F8C40")
bool cSC4ResidentialSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(7);
	stream.SetSint32(proximityTractSize);
	SC4WriteGZSerializable_006F8C40(stream, proximityMaps[0]);
	SC4WriteGZSerializable_006F8C40(stream, proximityMaps[1]);
	SC4WriteGZSerializable_006F8C40(stream, proximityMaps[2]);
	stream.SetSint32(populationTractSize);
	int i;
	for (i = 0; i < 3; i++)
		SC4WriteGZSerializable_006F8C40(stream, populationGrids[i]);
	SC4WriteGZSerializable_006F8C40(stream, averageAgeMap);
	unsigned j;
	stream.SetUint32(schoolCoverage.size());
	for (j = 0; j < schoolCoverage.size(); j++)
		SC4WriteGZSerializable_006F8C40(stream, schoolCoverage[j]);
	stream.SetUint32(hospitalCoverage.size());
	for (j = 0; j < hospitalCoverage.size(); j++)
		SC4WriteGZSerializable_006F8C40(stream, hospitalCoverage[j]);
	SC4WriteGZSerializable_006F8C40(stream, schoolGrades);
	SC4WriteGZSerializable_006F8C40(stream, hospitalGrades);
	stream.SetSint32(quotientTractSize);
	for (i = 0; i < 3; i++)
		SC4WriteGZSerializable_006F8C40(stream, eqGrids[i]);
	for (i = 0; i < 3; i++)
		SC4WriteGZSerializable_006F8C40(stream, hqGrids[i]);
	stream.SetFloat32(field_0x98);
	stream.SetFloat32(field_0x9c);
	stream.SetUint32(updateState);
	bool changed = buildingsChanged || updateState != 10;
	stream.SetUint8(changed);
	stream.SetSint32(population);
	WriteDepartmentData(stream, health);
	WriteDepartmentData(stream, education);
	WriteRef_006F8C40(stream, newSchools);
	WriteRef_006F8C40(stream, newHospitals);
	WriteRef_006F8C40(stream, newOtherBuildings);
	stream.SetUint32(schools.size());
	for (j = 0; j < schools.size(); j++)
		WriteRef_006F8C40(stream, schools[j]);
	stream.SetUint32(hospitals.size());
	for (j = 0; j < hospitals.size(); j++)
		WriteRef_006F8C40(stream, hospitals[j]);
	WriteRef_006F8C40(stream, otherBuildings);
	WriteD2_006F8C40(stream, tractIterator);
	stream.SetUint64(totalLifeExpectancy);
	stream.SetSint32(newPopulation);
	WriteU8_006F8C40(stream, globalAutoBudgetForSchools);
	WriteU8_006F8C40(stream, globalAutoBudgetForHospitals);
	return true;
}
#pragma code_seg()
