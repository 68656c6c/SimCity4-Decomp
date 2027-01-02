#include "cIGZMessage2Standard.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Lot.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E2920")
bool cSC4PoliceSimulator::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *standardMessage = static_cast<cIGZMessage2Standard *>(message);
	cSC4ProtectionSimulator::DoMessage(message);
	switch (standardMessage->GetType())
	{
	case 0xc53d10aa:
	{
		uint32_t group = standardMessage->GetData1();
		uint32_t instance = standardMessage->GetData2();
		if (group == 0xe7e2c2db && instance == 0x28dfcf89)
			ReadSimulatorTunableValues();
		break;
	}
	case 0xa159d95:   // a crime, with the lot where it happened
	{
		cIGZUnknown *unknown = standardMessage->GetIGZUnknown();
		cISC4Lot *lot = 0;
		unknown->QueryInterface(0xe818fced, (void **)&lot);
		if (lot)
		{
			int32_t cellX, cellZ;
			lot->GetLocation(cellX, cellZ);
			uint8_t protection = protectionGrid->GetCellValue(cellX, cellZ);
			cISC4Occupant *station = GetNearestStation(cellX, cellZ);
			if (protection > arrestThreshold)
			{
				arrests++;
				if (station)
					UpdatePoliceStationCrimeStats(station, kCrimeWithArrest);
			}
			else
			{
				unsolvedCrimes++;
				if (station)
					UpdatePoliceStationCrimeStats(station, kUnsolvedCrime);
			}
			crimes++;
			if (lot)
				lot->Release();
		}
		break;
	}
	case 0x8dac3e7:   // for a department of the budget
	{
		uint32_t department = jailDepartmentBudget->GetDepartmentID();
		if (standardMessage->GetData2() == department)
			RecalculateCriminalStatistics();
		break;
	}
	}
	return true;
}
#pragma code_seg()
