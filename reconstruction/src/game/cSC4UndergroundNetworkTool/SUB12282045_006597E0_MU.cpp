// cSC4UndergroundNetworkTool: preview of one underground cell (0x006597E0): finds or creates the occupant, with the cell
// heights lowered by the depth of the tunnel, puts it into the list of new or existing occupants and highlights it.
// Types as in the integrated 0x006596C0.
#include <list>
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

struct tCellPosition_006597E0 { int x, z; };

class cNetworkModel_006597E0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c(int value);
};
// Still a private copy of the interface in cISC4NetworkOccupant.h.
class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void SetNetworkFlag(uint32_t flag);   // +0x28
	virtual void vfn_0x2c(uint32_t flag);   // +0x2c
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void SetQuadDraw(uint32_t pieceId, uint8_t rotation);   // +0x78
	virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90();
	virtual void SetEdgeTypesFlag(int network, uint32_t flags);   // +0x94
	virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc(); virtual class cNetworkModel_006597E0 *AsOccupant(); virtual void vfn_0xc4();
	virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
	virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4();
	virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
	virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c(); virtual void vfn_0x120(); virtual void vfn_0x124();
	virtual void vfn_0x128(); virtual void vfn_0x12c(); virtual void vfn_0x130(); virtual void vfn_0x134(); virtual void vfn_0x138(); virtual void vfn_0x13c();
	virtual void vfn_0x140(); virtual void vfn_0x144(); virtual void vfn_0x148(); virtual void vfn_0x14c();
	virtual void vfn_0x150(const float *heights);   // +0x150
	virtual void vfn_0x154();
	virtual void vfn_0x158(bool value);   // +0x158
	virtual void vfn_0x15c(); virtual void vfn_0x160();
	virtual void vfn_0x164(int value);   // +0x164
	virtual void vfn_0x168(int value);   // +0x168
	virtual void vfn_0x16c(int value); virtual void vfn_0x170(); virtual void vfn_0x174(); virtual void vfn_0x178();
	virtual void vfn_0x17c(const float *heights);   // +0x17c
};
class cSC4UndergroundOccupant : public cISC4NetworkOccupant, public cISC4Occupant {};

class cSC4UndergroundNetworkTool : public cSC4NetworkTool
{
public:
	virtual int32_t GetNetworkType();   // +0x144, slot 81
	virtual void CreateOccupant(cSC4NetworkCellInfo *info, cSC4UndergroundOccupant **occupant, float (*vertices)[3], int options);   // +0x148

	bool CreateNewUndergroundOccupant(cSC4NetworkCellInfo *info, const tSolvedCell *cell, cSC4UndergroundOccupant **occupant, bool *existing);
	void AddCellPreview(cSC4NetworkCellInfo &info, const tSolvedCell &cell);   // 0x006597E0

	char unknown_0x368[4];
	float undergroundDepth;                 // +0x36c
	char pad_0x370[0x384 - 0x370];
	std::list<cSC4UndergroundOccupant *> newOccupants;        // +0x384
	std::list<cSC4UndergroundOccupant *> existingOccupants;   // +0x388
};
bool __cdecl FindUndergroundOccupant_006597E0(tCellPosition_006597E0 position, cSC4UndergroundOccupant **occupant, int network);   // 0x006584D0

#pragma code_seg(".text$006597E0")
void cSC4UndergroundNetworkTool::AddCellPreview(cSC4NetworkCellInfo &info, const tSolvedCell &cell)
{
	if (info.isNew)
	{
		cSC4NetworkCellInfo buried(info);
		float heights[4];   // filled, not read here
		for (int i = 0; i < 4; i++)
		{
			int corner = info.vertices[i];
			float height = terrain->GetAltitude(corner);
			heights[i] = height;
			buried.heights[i] = height - undergroundDepth;
		}
		cSC4UndergroundOccupant *occupant;   // set to 0 by FindUndergroundOccupant() when there is none
		bool existing;
		if (!FindUndergroundOccupant_006597E0(reinterpret_cast<const tCellPosition_006597E0 &>(info.x), &occupant, GetNetworkType()))
		{
			if (CreateNewUndergroundOccupant(&buried, &cell, &occupant, &existing))
			{
				occupant->AsOccupant()->vfn_0x7c(1);
				occupant->vfn_0x16c(1);
				if (!existing && occupantManager)
					info.isInserted = occupantManager->InsertOccupant(occupant, insertOptions);
				newOccupants.push_back(occupant);
			}
		}
		else
			existingOccupants.push_back(occupant);
		if (occupant)
			occupant->SetHighlight(1, 0);
	}
}
#pragma code_seg()
