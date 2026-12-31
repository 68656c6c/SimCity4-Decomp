// cSC4ViewInputControlQuery::DescribeCell: the line of the debug query with zone, land value, altitude, power, pollution, landfill, traffic and jobs of a cell.
#include "cISC4City.h"
#include "cISC4FlammabilitySimulator.h"
#include "cISC4LandfillDeveloper.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PollutionSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISTETerrain.h"
#include "cRZString.h"
#include "cS3DVector3.h"

template <class T> class cISC4SimGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual T GetCell(int x, int z);   // +0x1C
};
class cISC4TrafficSimulator::TrafficEdgeDensity
{
public:
	char pad_0x00[0x20];
	uint16_t total;   // +0x20
};

extern cISC4City *gCity;                                    // 0x00B43CEC
extern cISC4LandValueSimulator *gLandValueSimulator;        // 0x00B43D88
extern cISTETerrain *gTerrain;                              // 0x00B43CF4
extern cISC4PowerSimulator *gPowerSimulator;                // 0x00B43DA0
extern cISC4PollutionSimulator *gPollutionSimulator;        // 0x00B43D9C
extern cISC4FlammabilitySimulator *gFlammabilitySimulator;  // 0x00B43D7C
extern cISC4LandfillDeveloper *gLandfillDeveloper;          // 0x00B43D28
extern cISC4OccupantManager *gOccupantManager;              // 0x00B43D0C
extern cISC4LotManager *gLotManager;                        // 0x00B43D08
extern cISC4TrafficSimulator *gTrafficSimulator;            // 0x00B43DA8
extern const char *gNetworkNames[6];                        // 0x00B0972C
extern const char *gTravelTypeNames[9];                     // 0x00B09708

class cSC4ViewInputControlQuery
{
public:
	static void DescribeCell(uint32_t zone, const cS3DVector3 &position, cRZString &description);
};

#pragma code_seg(".text$004CE8A0")
void cSC4ViewInputControlQuery::DescribeCell(uint32_t zone, const cS3DVector3 &position, cRZString &description)
{
	int x, z;
	gCity->PositionToCell(position.x, position.z, x, z);
	cRZString text;
	cISC4LandValueSimulator *landValueSimulator = gLandValueSimulator;
	int landValue = landValueSimulator->GetIntrinsicLandValueMap()->GetCell(x, z);
	int intrinsicValue = landValueSimulator->GetLandValue(x, z);
	int wealth = landValueSimulator->GetLandValueType(x, z);
	cRZString wealthName;
	switch (wealth)
	{
	case 3: wealthName = "High"; break;
	case 2: wealthName = "Medium"; break;
	case 1: wealthName = "Low"; break;
	}
	cRZString zoneName("Unknown");
	switch (zone)
	{
	case 0: zoneName = "None"; break;
	case 1: zoneName = "R#"; break;
	case 2: zoneName = "R##"; break;
	case 3: zoneName = "R###"; break;
	case 4: zoneName = "C#"; break;
	case 5: zoneName = "C##"; break;
	case 6: zoneName = "C###"; break;
	case 7: zoneName = "Ir"; break;
	case 8: zoneName = "Il"; break;
	case 9: zoneName = "Ih"; break;
	case 10: zoneName = "Military"; break;
	case 11: zoneName = "Airport"; break;
	case 12: zoneName = "Seaport"; break;
	case 13: zoneName = "Spaceport"; break;
	case 14: zoneName = "Landfill"; break;
	case 15: zoneName = "Plopped Bldg"; break;
	}
	int altitude = static_cast<int>(gTerrain->GetAltitude(position.x, position.z));
	cISC4PowerSimulator *powerSimulator = gPowerSimulator;
	cRZString powerName;
	if (powerSimulator->GetSupplyValue(x, z))
		powerName = "Powered";
	else
		powerName = "Unpowered";
	cISC4PollutionSimulator *pollutionSimulator = gPollutionSimulator;
	int air, water, garbage;
	pollutionSimulator->GetAirValue(x, z, air);
	pollutionSimulator->GetWaterValue(x, z, water);
	pollutionSimulator->GetGarbageValue(x, z, garbage);
	int flammability = gFlammabilitySimulator->GetFlammabilityGrid()->GetCell(x, z);
	text.Sprintf("Zoned: %s\nLand Value %d:%d (%s)\nAlt: %d Flam: %d\n%s\nPollution: Air:%d Water:%d Garbage:%d Rad?:%d",
		zoneName.c_str(), landValue, intrinsicValue, wealthName.c_str(), altitude, flammability, powerName.c_str(), air, water, garbage, pollutionSimulator->IsRadioactive(x, z) != 0);
	if (zone == 14)
	{
		cRZString line;
		uint32_t used = 0;
		uint32_t total = 0;
		gLandfillDeveloper->GetLandfillUsage(used, total);
		line.Sprintf("Used landfill capacity: %.0f%%\n", static_cast<float>(used) / static_cast<float>(total));
		text += line;
	}
	cISC4Occupant *network = 0;
	if (gOccupantManager->GetFirstOccupantByStandardCityCell(network, x, z, 0xc772bf98))
	{
		cRZString line;
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		float capacities[6];
		float volumes[9];
		float networkVolumes[6];
		int i;
		capacities[0] = 0.0f;
		for (i = 1; i < 6; ++i)
			capacities[i] = trafficSimulator->GetCapacity(i, x, z);
		for (i = 0; i < 9; ++i)
		{
			cISC4TrafficSimulator::TrafficEdgeDensity *out = trafficSimulator->GetTrafficEdgeDensity(x, z, i, 0);
			cISC4TrafficSimulator::TrafficEdgeDensity *back = trafficSimulator->GetTrafficEdgeDensity(x, z, i, 1);
			volumes[i] = out->total + back->total;
		}
		// networkVolumes[5] is never set in the original either
		networkVolumes[0] = 0.0f;
		networkVolumes[1] = volumes[1] + volumes[4];
		networkVolumes[2] = volumes[3] + volumes[5];
		networkVolumes[3] = volumes[6];
		networkVolumes[4] = volumes[7];
		for (i = 0; i < 6; ++i)
		{
			if (capacities[i] != 0.0f)
			{
				line.Sprintf(" %s: cap(%.0f) vol(%.0f) cong(%.1f)", gNetworkNames[i], capacities[i], networkVolumes[i], networkVolumes[i] / capacities[i]);
				text += line;
			}
		}
		for (i = 0; i < 9; ++i)
		{
			if (volumes[i] != 0.0f)
			{
				line.Sprintf(" %s: %.0f", gTravelTypeNames[i], volumes[i]);
				text += line;
			}
		}
		text += " ";
		network->Release();
	}
	if (gLotManager->GetLot(x, z, false))
	{
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		unsigned char tripLength = trafficSimulator->GetTripLengthMap()->GetCell(x, z);
		if (tripLength != 0)
		{
			float length = trafficSimulator->GetTripScale() * tripLength * (1.0f / 255.0f);
			cRZString line;
			line.Sprintf("Trip length(%.2f) ", length);
			text += line;
		}
		else
			text += "Trip length(n/a) ";
	}
	cISC4Lot *lot = gLotManager->GetLot(x, z, false);
	if (lot && lot->GetTravelDesignate() == 0)
	{
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		cISCPropertyHolder *lotProperties = lot->AsPropertyHolder();
		int lowWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 0);
		int mediumWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 1);
		int highWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 2);
		cRZString line;
		line.Sprintf("Jobs %d:%d:%d", lowWealthJobs, mediumWealthJobs, highWealthJobs);
		text += line;
	}
	description += text;
}
#pragma code_seg()
