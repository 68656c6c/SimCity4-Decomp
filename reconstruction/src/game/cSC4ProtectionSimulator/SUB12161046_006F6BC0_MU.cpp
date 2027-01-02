#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "cISC4ZoneManager.h"
#include "cRZString.h"
#include "cSC4ProtectionSimulator.h"
#include "SC4MessageIDs.h"

// The second base of the grids is cIGZSerializable. With only its first slot here, the class tables that this source emits keep the size they have in the build.
class cIGZSerializablePart_006F6BC0
{
public:
	cIGZSerializablePart_006F6BC0() {}
	virtual void vfn_0x00_006F6BC0();
};

// The grid that the program makes: 0x44 bytes, class tables 0x00A878C0 and 0x00A878A4 for uint8_t, 0x00A879E0 and 0x00A879C4 for int16_t.
template <class T, uint32_t CLASS_ID> class cSC4SimGrid_006F6BC0 : public cISC4SimGrid<T>, public cIGZSerializablePart_006F6BC0
{
public:
	cSC4SimGrid_006F6BC0() : field_0x08(false), field_0x0c(0), classID(CLASS_ID), field_0x18(0) {}

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetInstanceID() const;
	virtual bool SetInstanceID(uint32_t instanceID);
	virtual T GetCellValue(int32_t cellX, int32_t cellZ) const;
	virtual T GetAverageValueInCellRect(int32_t left, int32_t top, int32_t right, int32_t bottom) const;
	virtual bool SetTractSize(int32_t size);
	virtual int32_t GetTractSize() const;
	virtual int32_t GetTractShift() const;
	virtual int32_t GetTractCountX() const;
	virtual int32_t GetTractCountZ() const;
	virtual float GetTractWidthX() const;
	virtual float GetTractWidthZ() const;
	virtual float GetOneOverTractWidthX() const;
	virtual float GetOneOverTractWidthZ() const;
	virtual bool TractIsInBounds(uint32_t tractX, uint32_t tractZ) const;
	virtual bool PositionToTract(float x, float z, int32_t &tractX, int32_t &tractZ) const;
	virtual bool TractCornerToPosition(int32_t tractX, int32_t tractZ, float &x, float &z) const;
	virtual bool TractCenterToPosition(int32_t tractX, int32_t tractZ, float &x, float &z) const;
	virtual T GetTractValue(int32_t tractX, int32_t tractZ) const;
	virtual T GetAverageValueInTractRect(int32_t left, int32_t top, int32_t right, int32_t bottom) const;
	virtual const std::vector<std::vector<T> > &GetGridData() const;
	virtual std::vector<std::vector<T> > &GetGridData();
	virtual void SetTractValue(int32_t tractX, int32_t tractZ, T value);
	virtual void SetTractValues(T value);

	virtual void vfn_0x00_006F6BC0();

private:
	bool field_0x08;
	int32_t field_0x0c;
	uint32_t classID;                     // +0x10
	int32_t field_0x14;
	int32_t field_0x18;
	char pad_0x1c[0x1c];
	std::vector<std::vector<T> > tracts;  // +0x38
};

extern cISC4City *gCity_00B43CEC;
extern cISC4ZoneManager *gZoneManager_00B43D14;
extern cISC4Simulator *gSimulator_00B43D5C;
extern cIGZMessageServer2 *gMessageServer_00B43CCC;
extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006F6BC0")
bool cSC4ProtectionSimulator::ProtectionInit()
{
	if (!city)
	{
		city = gCity_00B43CEC;
		city->AddRef();
	}
	if (!budgetSimulator)
	{
		budgetSimulator = city->GetBudgetSimulator();
		budgetSimulator->AddRef();
	}
	if (!zoneManager)
	{
		zoneManager = gZoneManager_00B43D14;
		zoneManager->AddRef();
	}
	if (!protectionGrid)
	{
		protectionGrid = new cSC4SimGrid_006F6BC0<uint8_t, 0x49b9e602>;
		protectionGrid->AddRef();
		protectionGrid->Init();
		protectionGrid->SetTractSize(tractSize);
		protectionGrid->SetTractValues(0);
	}
	if (!unadjustedGrid)
	{
		unadjustedGrid = new cSC4SimGrid_006F6BC0<int16_t, 0x49b9e605>;
		unadjustedGrid->AddRef();
		unadjustedGrid->Init();
		unadjustedGrid->SetTractSize(tractSize);
		unadjustedGrid->SetTractValues(0);
	}
	tractIterator.SetArea(0, 0, protectionGrid->GetTractCountX() - 1, protectionGrid->GetTractCountZ() - 1);
	cISC4Simulator *simulator = gSimulator_00B43D5C;
	if (simulator)
	{
		cRZString name("cSC4ProtectionSimulator");
		simulator->AddAgent(this, 4, name, 2);
		simulator->AddAgent(this, 6, name, 2);
	}
	if (!messageServer)
	{
		messageServer = gMessageServer_00B43CCC;
		messageServer->AddRef();
		messageServer->AddNotification(this, kSC4MessageInsertOccupant);
		messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
		messageServer->AddNotification(this, kSC4MessageBuildingOccupantStateChange);
		messageServer->AddNotification(this, 0x8dac3e7);
		messageServer->AddNotification(this, 0xe94671eb);
		messageServer->AddNotification(this, 0x894671f6);
		messageServer->AddNotification(this, 0xe94671ec);
		messageServer->AddNotification(this, 0xe94671ed);
		messageServer->AddNotification(this, 0xc53d10aa);
	}
	gDispatchManager_00B43D04->RegisterDispatchSource(this);
	tractsPerDay = protectionGrid->GetTractCountX() * protectionGrid->GetTractCountZ() / daysPerCycle;
	return true;
}
#pragma code_seg()
