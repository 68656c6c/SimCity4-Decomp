#include "cIGZCheatCodeManager.h"
#include "cIGZCommandServer.h"
#include "cIGZMessageServer2.h"
#include "cIGZString.h"
#include "cISC4App.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cISC4WeatherSimulator.h"
#include "cISTETerrain.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"
#include "SC4MessageIDs.h"

extern cISC4App *gApp_00B43C94;
extern cIGZCheatCodeManager *gCheatCodeManager_00B43CAC;
extern cIGZCommandServer *gCommandServer_00B43CB0;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;
extern cISC4City *gCity_00B43CEC;
extern cISTETerrain *gTerrain_00B43CF4;
extern cISC4LotManager *gLotManager_00B43D08;
extern cISC4OccupantManager *gOccupantManager_00B43D0C;
extern cISC4Simulator *gSimulator_00B43D5C;
extern cISC4WeatherSimulator *gWeatherSimulator_00B43DAC;
extern const char *kSC4CheatCodeMakeFloraAvailableString;   // 0x00B0D2A0

// cRZString and cSC4FloraBlockingOccupantFilter with their class tables as numbers.
void RZSTLFree(void *block);
struct cRZString_006B2960
{
	int vtable;
	char *begin;
	int end;
	int capacity;
	int refCount;
	cRZString_006B2960 *Construct(const char *text);   // 0x00408480
	__forceinline void Destroy() { vtable = 0xa80810; if (begin) RZSTLFree(begin); }
};
struct cSC4FloraBlockingOccupantFilter_006B2960
{
	int vtable;
	int vtable2;
	int refCount;
	void ConstructBase();   // 0x005EA080
};
// mFloraDataMap, with the function that puts a new element in.
struct cFloraDataEntry_006B2960
{
	uint32_t type;
	cSC4StaticFloraData *data;
};
struct cFloraDataMap_006B2960
{
	void *Insert(void *result, cFloraDataEntry_006B2960 *entry);   // 0x004FB6C0
};

#pragma code_seg(".text$006B2960")
bool cSC4FloraSimulator::Init()
{
	if (isInitialized == false)
	{
		isInitialized = true;
		if (mbStaticInitialized == false)
		{
			mbStaticInitialized = true;
			gApp_00B43C94->RegisterShutdownCallbackFunction(StaticShutdown, 0);
			LoadAllStandardFloraTypes();
		}
		cIGZMessageServer2 *messageServer = gMessageServer_00B43CCC;
		if (messageServer != 0)
		{
			cIGZMessageTarget2 *self = this;
			messageServer->AddNotification(self, kSC4MessageTerrainHeightsChanged);
			messageServer->AddNotification(self, kSC4MessageInsertOccupant);
			messageServer->AddNotification(self, kSC4MessageRemoveOccupant);
			messageServer->AddNotification(self, 0xc53d10aa);
			messageServer->AddNotification(self, kSC4MessageCityEstablished);
			messageServer->AddNotification(self, kSC4MessageCityObliterated);
			messageServer->AddNotification(self, 0xab99a64b);
			gCommandServer_00B43CB0->RegisterCommand(0xab99a64b, "PlaceFlora", 0);
		}
		if (simulator == 0)
		{
			cISC4Simulator *newSimulator = gSimulator_00B43D5C;
			simulator = newSimulator;
			newSimulator->AddRef();
			cRZString_006B2960 name;
			name.Construct("cSC4FloraSimulator");
			cIGZMessageTarget2 *self = this;
			simulator->AddAgent(self, 4, reinterpret_cast<cIGZString &>(name), 3);
			simulator->AddAgent(self, 6, reinterpret_cast<cIGZString &>(name), 3);
			name.Destroy();
		}
		if (occupantManager == 0)
		{
			occupantManager = gOccupantManager_00B43D0C;
			occupantManager->AddRef();
		}
		if (weatherSimulator == 0)
		{
			weatherSimulator = gWeatherSimulator_00B43DAC;
			if (weatherSimulator != 0)
				weatherSimulator->AddRef();
		}
		if (terrain == 0)
		{
			terrain = gTerrain_00B43CF4;
			terrain->AddRef();
		}
		if (lotManager == 0)
		{
			lotManager = gLotManager_00B43D08;
			lotManager->AddRef();
		}
		if (blockingFilter == 0)
		{
			cSC4FloraBlockingOccupantFilter_006B2960 *memory = (cSC4FloraBlockingOccupantFilter_006B2960 *)operator new(0xc);
			cISC4OccupantFilter *filter;
			if (memory != 0)
			{
				memory->ConstructBase();
				memory->vtable = 0xab1374;
				memory->vtable2 = 0xab135c;
				filter = reinterpret_cast<cISC4OccupantFilter *>(memory);
			}
			else
				filter = 0;
			blockingFilter = filter;
			filter->AddRef();
		}
		cISC4City *city = gCity_00B43CEC;
		if (city != 0)
		{
			citySizeX = city->SizeX();
			citySizeZ = city->SizeZ();
			cellCountX = city->CellCountX();
			int countZ = city->CellCountZ();
			uint32_t tracts = (uint32_t)(cellCountX * countZ) / updatePeriod;
			cellCountZ = countZ;
			tractsPerMonth = tracts >> 2;
		}
		if (isLoaded == 0)
		{
			SC4Rect<int32_t> area;
			area.left = 0;
			area.top = 0;
			area.right = cellCountX / 2 - 1;
			area.bottom = cellCountZ / 2 - 1;
			RandomIterator *iterator = &tractIterator;
			iterator->SetArea(area);
			iterator->SetUseStep(false);
			iterator->Reset(true);
		}
		cSC4StaticFloraData *data = new cSC4StaticFloraData;
		data->AddRef();
		MakeDefaultStaticFloraData(data);
		{
			cFloraDataEntry_006B2960 entry;
			char result[8];
			entry.type = data->type;
			entry.data = data;
			reinterpret_cast<cFloraDataMap_006B2960 &>(mFloraDataMap).Insert(result, &entry);
		}
		ReadSimulatorTunableValues();
		isSimulationEnabled = city->GetEstablished() == 0;
		if (isPropagationEnabled)
			isSimulationEnabled = true;
		cIGZCheatCodeManager *cheats = gCheatCodeManager_00B43CAC;
		if (cheats != 0)
		{
			cRZString_006B2960 name;
			cheats->RegisterCheatCode(0x95bdc9c, reinterpret_cast<cIGZString &>(*name.Construct(kSC4CheatCodeMakeFloraAvailableString)));
			name.Destroy();
			cheats->AddNotification2(this, 0x95bdc9c);
		}
		cIGZPersistDBSegment *obliterated = *(cIGZPersistDBSegment **)((char *)gApp_00B43C94->GetNewCitySpecification() + 0x204);
		if (obliterated != 0)
			LoadObliterated(obliterated);
	}
	return true;
}
#pragma code_seg()
