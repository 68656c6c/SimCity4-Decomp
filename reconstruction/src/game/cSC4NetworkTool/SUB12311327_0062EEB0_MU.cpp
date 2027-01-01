// cSC4NetworkTool: places the occupant of an elevated network piece, builds the four support columns below it down to the terrain
// and adds the four triangles of every guide segment of the piece.
// The methods and the types of their arguments have the names of the Mac edition; the members are named after their use.
#include <vector>
#include <list>
#include <algorithm>
#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4OccupantManager.h"
#include "cISCResExemplar.h"
#include "cISCPropertyHolder.h"
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

// One object, not three locals: in the original's frame bottom, center and top lie in this order at esp+0x18, although
// separate locals would be laid out by their number of uses (top before center), and nothing later in the function shares
// their 20 bytes, so the object is declared at the top level of the function. Its real name is not known.
struct tColumnExtent
{
	float bottom;
	cS3DVector3 center;
	float top;
};
struct cTriangleIndices { uint32_t a, b, c; };

inline const float (*Points(const cS3DVector3 *points))[3]
{
	return reinterpret_cast<const float (*)[3]>(points);
}

#pragma code_seg(".text$0062EEB0")
void cSC4NetworkTool::InsertBridgePiece(const tBridgePiece &piece, cSC4NetworkCellInfo *cell, const cSC4NetworkBridgeTypeInfo &bridgeType, std::list<cISC4NetworkOccupant *> *created)
{
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;
	float corners[4][3];
	CreateNetworkOccupant(cell, occupant.AsPPObj(), corners, 0x49cc1bcd);
	cS3DVector3 position;
	occupant->AsOccupant()->GetPosition(&position);
	cS3DVector3 offset;
	offset.y = piece.height - position.y;
	offset.z = 0.0f;
	offset.x = 0.0f;
	SetExemplarForOccupant(occupant, piece.pieceId, &offset.x, piece.rotation, 0);
	occupant->SetQuadDraw(piece.pieceId, piece.rotation);
	occupant->ClearNetworkFlag(0x2000000);
	occupant->ClearNetworkFlag(0x4000000);
	occupant->SetNetworkFlag(0x8000000);
	if (occupant->GetNetworkFlag() & 0x10000000)
		occupant->ClearNetworkFlag(0x4000);
	else
		occupant->SetNetworkFlag(0x4000);

	cISCResExemplar *exemplar = GetOccupantExemplar(piece.pieceId, 0);
	if (exemplar)
	{
		if (!exemplar->AsISCPropertyHolder()->GetProperty(0xabe1b5a3))
		{
			occupant->SetPassageCeiling(*std::min_element(cell->heights, cell->heights + 4) - bridgeType.baseHeight);
		}
		exemplar->Release();
	}

	tColumnExtent column;
	if (piece.columnHeight >= 0.0f)
	{
		occupant->AsOccupant()->GetPosition(&column.center);
		int firstCorner = piece.rotation * 8;
		column.top = column.center.y - piece.columnHeight;
		column.bottom = 3.4028235e38f;
		for (int i = 0; i < 4; ++i)
		{
			float altitude = terrain->GetAltitude(cell->vertices[i]);
			if (altitude < column.bottom)
				column.bottom = altitude;
		}
		if (column.top >= column.bottom)
		{
			cS3DVector3 middle[4];
			cS3DVector3 low[4];
			cS3DVector3 high[4];
			for (int i = 0; i < 4; ++i)
			{
				if (piece.kind == 1)
				{
					const float *corner = &bridgeType.columnOffsetsKind1[firstCorner + i * 2];
					high[i].x = column.center.x + corner[0];
					high[i].z = column.center.z + corner[1];
				}
				else
				{
					const float *corner = &bridgeType.columnOffsets[firstCorner + i * 2];
					high[i].x = column.center.x + corner[0];
					high[i].z = column.center.z + corner[1];
				}
				high[i].y = column.top;
				low[i].x = high[i].x;
				low[i].y = column.bottom;
				low[i].z = high[i].z;
			}
			float waterLevel = terrain->GetWaterLevel(column.center.x, column.center.z);
			if ((low[0].y + low[1].y + low[2].y + low[3].y) * 0.25f < waterLevel)
			{
				for (int i = 0; i < 4; ++i)
				{
					middle[i].x = low[i].x;
					middle[i].z = low[i].z;
				}
				for (int i = 0; i < 4; ++i)
					middle[i].y = std::min<float>(high[i].y, waterLevel - 0.01);
				if ((high[0].y + high[1].y + high[2].y + high[3].y) * 0.25f > waterLevel)
					AddSupportColumnToOccupant(occupant, Points(high), Points(middle), false);
				AddSupportColumnToOccupant(occupant, Points(middle), Points(low), false);
			}
			else
			{
				AddSupportColumnToOccupant(occupant, Points(high), Points(low), false);
			}
		}
	}

	if (piece.suspenderFlags)
		AddSuspendedBridgeStructures(occupant, piece, cell, bridgeType);

	if (!piece.segments.empty())
	{
		for (std::vector<tBridgePiece::tSegment>::const_iterator segment = piece.segments.begin(), end = piece.segments.end(); segment != end; ++segment)
		{
			const tBridgePiece::tSegment &s = *segment;
			cS3DVector3 vertices[4];
			cTriangleIndices triangles[4];
			float texCoords[8];
			// y before x: found by trial (30 forms); decides only the order of the two operands of the sums
			vertices[0].y = s.from[1] + s.halfHeight;
			vertices[0].x = s.from[0];
			vertices[0].z = s.from[2];
			vertices[1].x = s.from[0];
			vertices[1].y = s.from[1] - s.halfHeight;
			vertices[1].z = s.from[2];
			vertices[2].x = s.to[0];
			vertices[2].y = s.to[1] - s.halfHeight;
			vertices[2].z = s.to[2];
			vertices[3].x = s.to[0];
			vertices[3].y = s.to[1] + s.halfHeight;
			vertices[3].z = s.to[2];
			texCoords[0] = 0.0f;
			texCoords[1] = 1.0f;
			texCoords[2] = 0.0f;
			texCoords[3] = 0.0f;
			texCoords[4] = 1.0f;
			texCoords[5] = 0.0f;
			texCoords[6] = 1.0f;
			texCoords[7] = 1.0f;
			triangles[0].a = 0;
			triangles[0].b = 1;
			triangles[0].c = 2;
			triangles[1].a = 0;
			triangles[1].b = 2;
			triangles[1].c = 3;
			triangles[2].a = 0;
			triangles[2].b = 2;
			triangles[2].c = 1;
			triangles[3].a = 0;
			triangles[3].b = 3;
			triangles[3].c = 2;
			occupant->AddPart(&vertices[0].x, texCoords, &triangles[0].a, s.texture);
			occupant->AddPart(&vertices[0].x, texCoords, &triangles[1].a, s.texture);
			occupant->AddPart(&vertices[0].x, texCoords, &triangles[2].a, s.texture);
			occupant->AddPart(&vertices[0].x, texCoords, &triangles[3].a, s.texture);
		}
	}

	if (isPlacing)
		ClearNetworkOccsFromCell(piece.x, piece.z, networkFilter);
	occupant->SetImmovable(true);
	if (occupantManager)
		cell->isInserted = occupantManager->InsertOccupant(occupant->AsOccupant(), insertOptions);
	if (created)
	{
		occupant->AsOccupant()->AddRef();
		created->push_back(occupant);
	}
}
#pragma code_seg()
