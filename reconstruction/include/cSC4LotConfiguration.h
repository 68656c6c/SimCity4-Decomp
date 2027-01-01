#ifndef SC4_CSC4LOTCONFIGURATION_H
#define SC4_CSC4LOTCONFIGURATION_H
// cSC4LotConfiguration: the plan of a lot, with its size, its conditions for growing and the objects on it, 0xC0 bytes.
// Virtual functions: the class table 0x00A8CEB8 that the constructor 0x004797A0 stores. Names and arguments: the Mac build, unless the line
// says otherwise; return types: cISC4LotConfiguration.h.
// Layout: the constructor and Shutdown 0x00479A10. Load 0x00479F70 and SaveToPropertyHolder 0x00478AC0 show
// what most members hold, 0x00477AC0 (IsCompatibleWithStyle) what styles holds.
// The names of the data members are ours.
#include <stddef.h>
#include <vector>
#include "cISC4LotConfiguration.h"
#include "cRZString.h"
#include "cSC4LotConfigurationObject.h"
#include "SC4Rect.h"

class cISCPropertyHolder;

class cSC4LotConfiguration : public cISC4LotConfiguration
{
public:
	cSC4LotConfiguration();   // 0x004797A0

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x004777B0
	virtual uint32_t AddRef();   // 0x005F47F0
	virtual uint32_t Release();   // 0x00479CE0
	virtual uint32_t GetID() const;   // 0x004777E0
	virtual bool GetName(cIGZString &name) const;   // 0x004777F0
	virtual bool BelongsToFamily(uint32_t family) const;   // 0x00477A90
	virtual std::vector<uint32_t> *GetFamilyIDArray();   // 0x00477810
	virtual void GetSize(uint32_t &width, uint32_t &depth) const;   // 0x00477820
	virtual float GetMaximumSlope() const;   // 0x00477840
	virtual float GetMinimumSlope() const;   // 0x00477850
	virtual float GetMaximumSlopeBeforeFoundation() const;   // 0x00477860
	virtual uint8_t GetGrowthStage() const;   // 0x00477870
	virtual uint16_t GetMinBuildingCapacity() const;   // 0x004798E0
	virtual uint16_t GetMaxBuildingCapacity() const;   // 0x004798F0
	virtual bool IsCompatibleWithWater() const;   // 0x00477880
	virtual bool IsCompatibleWithZoneType(int32_t zone) const;   // 0x00477D00
	virtual bool IsCompatibleWithWealthType(int32_t wealth) const;   // 0x00477D50
	virtual bool IsCompatibleWithPurposeType(int32_t purpose) const;   // 0x00477DA0
	virtual bool IsCompatibleWithStyleType(uint32_t style) const;   // 0x00477AC0, IsCompatibleWithStyle in the Mac build
	virtual bool IsCompatibleWithMonopolyPieceUse(uint32_t use) const;   // 0x004FC900
	virtual bool IsDoConstruction() const;   // 0x00479900
	virtual void GetRequiredRoads(std::vector<bool> &required) const;   // 0x00478200
	virtual uint32_t GetLotConfigurationObjectCount();   // 0x00477AF0
	virtual std::vector<cSC4LotConfigurationObject> *GetLotConfigurationObjectArray();   // 0x00477890
	virtual cSC4LotConfigurationObject *GetPrimaryBuildingConfigurationObject();   // 0x00477DF0
	virtual cSC4LotConfigurationObject *GetPrimaryBaseConfigurationObject();   // 0x00477E00
	virtual cSC4LotConfigurationObject *GetPrimaryFoundationConfigurationObject();   // 0x00477E10
	virtual bool HasObjectsOfType(uint32_t type);   // 0x00477B60, signed long in the Mac build
	virtual std::vector<uint32_t> *GetRetainingWallIDArray();   // 0x004778A0
	virtual std::vector<uint32_t> *GetFenceIDArray();   // 0x004778B0
	virtual std::vector<int8_t> *GetFenceSegmentPositionArray();   // 0x004778C0, returns fenceSegments, whose elements have 4 bytes; the return type is that of the interface
	virtual bool Load(const cGZPersistResourceKey &key, uint8_t detail);   // 0x00479F70
	virtual bool Save(const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment);   // 0x00479580
	virtual ~cSC4LotConfiguration();   // 0x00479C20, slot 33 is 0x00479F50

	bool Shutdown();   // 0x00479A10, sets the members back to the values of the constructor, except refCount and styles
	bool SaveToPropertyHolder(cISCPropertyHolder *holder);   // 0x00478AC0
	static void ConvertPropertiesToObjectArray(cISCPropertyHolder *properties, std::vector<cSC4LotConfigurationObject> *objects, uint8_t version, uint8_t detail);   // 0x00479D10
	static void ConvertObjectArrayToProperties(cISCPropertyHolder *holder, std::vector<cSC4LotConfigurationObject> *objects);   // 0x004783A0

	uint32_t refCount;                                // +0x04
	uint32_t id;                                      // +0x08
	cRZString name;                                   // +0x0C
	uint8_t width;                                    // +0x20, in cells
	uint8_t depth;                                    // +0x21
	std::vector<uint32_t> familyIDs;                  // +0x24
	float maximumSlope;                               // +0x30
	float minimumSlope;                               // +0x34
	float maximumSlopeBeforeFoundation;               // +0x38
	uint8_t growthStage;                              // +0x3C
	int16_t minBuildingCapacity;                      // +0x3E
	int16_t maxBuildingCapacity;                      // +0x40
	bool compatibleWithWater;                         // +0x42
	std::vector<bool> zoneTypes;                      // +0x44, 16 of them
	std::vector<bool> wealthTypes;                    // +0x58, 4 of them
	std::vector<bool> purposeTypes;                   // +0x6C, 9 of them
	std::vector<uint32_t> styles;                     // +0x80
	bool field_0x8C;                                  // +0x8C
	bool doConstruction;                              // +0x8D, IsDoConstruction returns it
	uint8_t requiredRoads;                            // +0x8E, one bit for each side
	std::vector<cSC4LotConfigurationObject> objects;  // +0x90
	std::vector<uint32_t> retainingWallIDs;           // +0x9C
	std::vector<uint32_t> fenceIDs;                   // +0xA8
	std::vector<SC4Rect<int8_t> > fenceSegments;      // +0xB4, the type is the argument of cSC4WinLotConfigurationEditor::ToggleFence 0x0047E890
};

struct cSC4LotConfigurationLayout
{
	typedef char AtWidth[offsetof(cSC4LotConfiguration, width) == 0x20 ? 1 : -1];
	typedef char AtGrowthStage[offsetof(cSC4LotConfiguration, growthStage) == 0x3C ? 1 : -1];
	typedef char AtZoneTypes[offsetof(cSC4LotConfiguration, zoneTypes) == 0x44 ? 1 : -1];
	typedef char AtStyles[offsetof(cSC4LotConfiguration, styles) == 0x80 ? 1 : -1];
	typedef char AtRequiredRoads[offsetof(cSC4LotConfiguration, requiredRoads) == 0x8E ? 1 : -1];
	typedef char AtObjects[offsetof(cSC4LotConfiguration, objects) == 0x90 ? 1 : -1];
	typedef char AtFenceSegments[offsetof(cSC4LotConfiguration, fenceSegments) == 0xB4 ? 1 : -1];
	typedef char Size[sizeof(cSC4LotConfiguration) == 0xC0 ? 1 : -1];
};

#endif
