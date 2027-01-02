#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
#include "cISC4Occupant.h"
#include "cISC4ZoneManager.h"
#include "cISC4OccupantManager.h"
#include "SC4MessageIDs.h"

// The text of cRZAutoRefCount.h, but operator= reads the old pointer after the test (with the header: 2 rows).
// Smart pointer that releases a GZCOM interface when it goes out of scope.

// cISC4LotBaseTextureOccupant::LotBaseTextureSpecification, one tile of a lot base texture.
struct LotBaseTextureSpecification_006BA470
{
	LotBaseTextureSpecification_006BA470()  // 0x005CA770
	{
		textureID = 0;
		x = 0;
		z = 0;
		rotation = 0;
		mirrored = 0;
		field_0x0c = 0xff;
		frame = 0xff;
		alpha = 0xff;
		blue = 0xff;
		green = 0xff;
		red = 0xff;
	}

	uint32_t textureID;
	uint8_t x, z;
	uint8_t rotation, mirrored;
	uint8_t red, green, blue, alpha;
	uint8_t field_0x0c;
	uint8_t frame;  // 0xff: a random frame
};

class cISC4LotBaseTextureOccupant_006BA470 : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant();
	virtual void vfn_0x10();
	virtual void SetUsage(int32_t usage);
	virtual void vfn_0x18();
	virtual void vfn_0x1C();
	virtual void SetTextureSpecification(const LotBaseTextureSpecification_006BA470 *textures, uint32_t count, bool *changed);
};

class cSC4LotBaseTextureOccupant_006BA470 : public cISC4LotBaseTextureOccupant_006BA470
{
public:
	cSC4LotBaseTextureOccupant_006BA470();  // 0x005E05B0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	void *operator new(unsigned int size);  // 0x005DECF0

private:
	uint8_t pad_0x04[0x5C];
};

cIGZCOM *GZCOM();  // 0x0090DDF1

extern cISC4ZoneManager *gSC4ZoneManager_006BA470;  // 0x00B43D14


class cSC4LandfillZone_006BA470
{
public:
	void SetEmptyCellTexture(uint8_t cellX, uint8_t cellZ);

private:
	uint8_t pad_0x00[0x68];
	cISC4OccupantManager *mOccupantManager;  // +0x68
};

// The zone manager pointer is a local: the binary loads it before it stores the cell in the texture.
#pragma code_seg(".text$006BA470")
void cSC4LandfillZone_006BA470::SetEmptyCellTexture(uint8_t cellX, uint8_t cellZ)
{
	cISC4ZoneManager *zoneManager = gSC4ZoneManager_006BA470;
	LotBaseTextureSpecification_006BA470 texture;
	texture.textureID = 0x1005;
	texture.frame = 0;
	texture.x = cellX;
	texture.z = cellZ;
	texture.alpha = zoneManager->GetZoneDisplayAlpha();
	texture.field_0x0c = 1;

	cRZAutoRefCount<cISC4LotBaseTextureOccupant_006BA470> baseTexture;
	if (!GZCOM()->GetClassObject(0xc97f987c, 0x097f6d98, baseTexture.AsPPVoid()))
		baseTexture = new cSC4LotBaseTextureOccupant_006BA470();
	baseTexture->AsOccupant()->Init();
	baseTexture->SetUsage(1);
	baseTexture->SetTextureSpecification(&texture, 1, 0);
	cISC4Occupant *occupant = baseTexture->AsOccupant();
	if (occupant->IsFlagSet(1))
	{
		mOccupantManager->MoveOccupant(occupant, 0);
		occupant->PostOccupantMessage(kSC4MessageChangeOccupant, 0);
	}
	else
		mOccupantManager->InsertOccupant(occupant, 0);
}
#pragma code_seg()
