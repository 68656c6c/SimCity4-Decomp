// cSTESurfaceWater_0073FE70::Init (class and function name from the Mac class tables)
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4Simulator.h"
#include "SC4CellRegion.h"
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"
#include "SC4MessageIDs.h"

// the game's vectors take the fill value of resize by reference
class cWaterVertexVector_0073FE70 : public std::vector<cSTEWaterVertex>
{
public:
	void resize(uint32_t count);                               // 0x73FE20
};
class cFloatVector_0073FE70 : public std::vector<float>
{
public:
	void resize(uint32_t count, const float &value = 0.0f);    // 0x464130
};

class cSC4SimGridFloat_0073FE70                                         // the class name is a guess
{
public:
	cSC4SimGridFloat_0073FE70(uint32_t type);                           // 0x45F9B0
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(uint32_t id);
	virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24(int value);
	char pad_0x04[0x40];
};
extern cSTETerrain *DAT_00b43cf4_0073FE70;
extern cIGZMessageServer2 *DAT_00b43ccc_0073FE70;
extern cISC4Simulator *DAT_00b43d5c_0073FE70;
extern cISC4City *DAT_00b43cec_0073FE70;
cIGZMessageServer2 *__cdecl FUN_00602600_0073FE70();

class cSTESurfaceWater_0073FE70 : public cISTESurfaceWater, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool Init();
	void ResetWaterToSeaLevel_0073FE70(const SC4Rect<int32_t> &vertexArea_0073FE70);    // 0x73D180

	bool initialized;                                          // +0x0c
	uint32_t refCount;                                         // +0x10
	cRZAutoRefCount<cSTETerrain> terrain;                      // +0x14
	cWaterVertexVector_0073FE70 vertices;                               // +0x18
	char pad_0x24[0x10];
	bool field_0x34;
	int field_0x38;
	SC4CellRegion<int32_t> *region;                                    // +0x3c
	cFloatVector_0073FE70 field_0x40;
	cSC4SimGridFloat_0073FE70 *field_0x4c;
};
#pragma code_seg(".text$0073FE70")
bool cSTESurfaceWater_0073FE70::Init()
{
	if (!initialized)
	{
		terrain = DAT_00b43cf4_0073FE70;
		if (!terrain)
			return false;
		uint32_t count = terrain->vertexCount;
		vertices.resize(count);
		field_0x40.resize(count);
		if (!region)
		{
			SC4Rect<int32_t> vertexArea_0073FE70(0, 0, terrain->vertexCountX - 1, terrain->vertexCountZ - 1);
			region = new SC4CellRegion<int32_t>(vertexArea_0073FE70, false);
		}
		field_0x34 = false;
		field_0x38 = 0;
		if (!field_0x4c)
		{
			field_0x4c = new cSC4SimGridFloat_0073FE70(0x49b9e600);
			field_0x4c->vfn_0x04();
			field_0x4c->vfn_0x0c();
			field_0x4c->vfn_0x24(1);
			field_0x4c->vfn_0x18(0x4be3618b);
		}
		cIGZMessageServer2 *messageServer = DAT_00b43ccc_0073FE70;
		if (messageServer)
		{
			messageServer->AddNotification(this, kSC4MessagePostCityInit);
			messageServer->AddNotification(this, kSC4MessageCityEstablished);
			messageServer->AddNotification(this, kSC4MessageCityObliterated);
			messageServer->AddNotification(this, kSC4MessageNetworkOccupantUsableChange);
			messageServer->AddNotification(this, kSC4MessageInsertOccupant);
			messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
		}
		cISC4Simulator *simulator = DAT_00b43d5c_0073FE70;
		if (simulator)
		{
			cRZString name("cSTESurfaceWater");
			simulator->AddAgent(this, 4, name, 2);
		}
		cIGZMessageServer2 *systemMessageServer = FUN_00602600_0073FE70();
		if (systemMessageServer)
			systemMessageServer->AddNotification(this, 0xc0);
		ResetWaterToSeaLevel_0073FE70(terrain->bounds);
		DAT_00b43cec_0073FE70->GetEstablished();
		initialized = true;
	}
	return true;
}
#pragma code_seg()
