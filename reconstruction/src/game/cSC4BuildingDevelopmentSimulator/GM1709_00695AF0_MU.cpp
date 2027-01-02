#include "cISC4FoundationOccupant.h"
#include "cISC4LotDeveloper.h"
#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct NewFoundation_00695AF0   // cSC4FoundationOccupant, which has no complete header yet: cISC4FoundationOccupant, then cISC4Occupant
{
	NewFoundation_00695AF0();   // 0x005D6440
	static void *operator new(size_t size);   // 0x005D6220

	uint8_t pad_0x00[4];
	uint8_t occupant[0x58];   // +0x04, cISC4Occupant
};
template <class T> inline const T &Max_00695AF0(const T &a, const T &b) { return a < b ? b : a; }

#pragma code_seg(".text$00695AF0")
bool cSC4BuildingDevelopmentSimulator::AddNewFoundationOccupant(uint32_t type, int32_t usage, float *position, float sizeX, float sizeZ, int32_t orientation, float altitude)
{
	bool added = false;
	cS3DVector3 *center = reinterpret_cast<cS3DVector3 *>(position);
	NewFoundation_00695AF0 *newOccupant = new NewFoundation_00695AF0;
	cISC4FoundationOccupant *foundation = reinterpret_cast<cISC4FoundationOccupant *>(newOccupant);
	foundation->AddRef();
	foundation->SetFoundationType(type);
	if (LoadFoundationProperties(foundation, type)) {
		SC4Rect<int32_t> cells;
		{   // `area` and `size` below share their place on the stack, so each has a block of its own
			SC4Rect<float> area;
			double halfX = sizeX * 0.5;
			area.left = static_cast<float>(center->x - halfX);
			double halfZ = sizeZ * 0.5;
			area.top = static_cast<float>(center->z - halfZ);
			area.right = static_cast<float>(center->x + halfX);
			area.bottom = static_cast<float>(center->z + halfZ);
			area.left -= -0.5f;
			area.top -= -0.5f;
			area.right -= 0.5f;
			area.bottom -= 0.5f;
			GetStandardCityCellArea(area, cells);
		}
		if (center->y < 0.0f)
			center->y = lotDeveloper->GetLowestOrHighestAreaAltitude(cells, false, true);
		float bottom = altitude >= 0.0f ? altitude : lotDeveloper->GetLowestOrHighestAreaAltitude(cells, true, true);
		float height = center->y - bottom;
		{
			float sizeY = Max_00695AF0(height, 0.5f);
			cS3DVector3 size;
			size.x = sizeX;
			size.y = sizeY;
			size.z = sizeZ;
			cISC4Occupant *occupant = reinterpret_cast<cISC4Occupant *>(newOccupant->occupant);
			occupant->SetPosition(center);
			foundation->SetSize(&size.x);
			foundation->SetUsage(usage);
			foundation->SetOrientation(orientation);
			occupant->Init();
		}
		added = AddNewFoundationOccupant(foundation);
	}
	foundation->Release();
	return added;
}
#pragma code_seg()
