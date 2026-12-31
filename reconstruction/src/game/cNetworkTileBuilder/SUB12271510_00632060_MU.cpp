#include <vector>
#include "tCellPoint.h"
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
struct tColor_00632060
{
	float m[4];
	void SetAll(float value) { for (int i = 0; i < 4; ++i) m[i] = value; }
};
struct tCornerHeights_00632060 { float y[4]; float &operator[](int corner) { return y[corner]; } };
struct tNetworkTile_00632060                   // 0x50 bytes, copy constructor 0x006267D0
{
	uint32_t occupantType;            // +0x00
	int x, z;                         // +0x04
	uint32_t pieceId;                 // +0x0c
	uint8_t rotation;                 // +0x10
	tCornerHeights_00632060 heights;           // +0x14
	float baseHeight;                 // +0x24
	int networkFlags;                 // +0x28
	tColor_00632060 color;                     // +0x2c
	int texture;                      // +0x3c
	uint8_t edgeFlags;                // +0x40
	std::vector<uint32_t> extras;     // +0x44
	tNetworkTile_00632060() {}
};
struct tTileRun_00632060                       // the tiles built for one piece of road
{
	int i0x0;
	int firstRow, lastRow;            // +0x04
	int elementIndex;                 // +0x0c
	float height;                     // +0x10
	int i0x14, i0x18;
	std::vector<tNetworkTile_00632060> tiles;  // +0x1c
};
struct tPatternTile_00632060 { float heightOffset; uint32_t pieceId; uint8_t rotation; int networkFlags; int slopeKind; };   // 0x14 bytes
struct tPattern_00632060 { tPatternTile_00632060 *tiles; int i0x4, i0x8; float *rowHeights; };
struct tNetworkElement_00632060                // 0x178 bytes
{
	char pad_0x00[0xc];
	uint32_t width;                   // +0x0c
	char pad_0x10[0x9c - 0x10];
	float pillarHeight;               // +0x9c
	float slopeHeight;                // +0xa0
	int slopeTexture;                 // +0xa4
	char pad_0xa8[0xd4 - 0xa8];
	float heightOffset;               // +0xd4
	char pad_0xd8[0x178 - 0xd8];
};
struct tElementTable_00632060 { char pad_0x00[0x30]; tNetworkElement_00632060 *elements; };
struct tRowSpan_00632060 { int first, last, i0x8; };
extern const int gFirstCorner_00632060[4];                                     // 0x00AA8970, by rotation
void ShadeSlope_00632060(tNetworkTile_00632060 *tiles, int rows, int columns, float height, int mode);   // 0x0062E690
class cNetworkTileBuilder_00632060             // TODO(layout): class not identified, only the members used here
{
public:
	void AppendTiles(tTileRun_00632060 *run, tPattern_00632060 *pattern);
	char pad_0x00[0x54];
	tRowSpan_00632060 *rows;                   // +0x54
	char pad_0x58[8];
	tCellPoint *cells;                // +0x60
	char pad_0x64[0x18];
	int direction;                    // +0x7c
	char pad_0x80[0x358 - 0x80];
	tElementTable_00632060 *table;             // +0x358
};
#pragma code_seg(".text$00632060")
void cNetworkTileBuilder_00632060::AppendTiles(tTileRun_00632060 *run, tPattern_00632060 *pattern)
{
	const tNetworkElement_00632060 &element = table->elements[run->elementIndex];
	uint8_t rotation = (uint8_t)((direction / 2 + 3) % 4);
	bool forward = rotation == 0 || rotation == 1;
	float pillarHeight = element.pillarHeight;
	float slopeHeight = element.slopeHeight;
	int row = 0;
	int tileIndex = 0;
	int slopeRow = -1;
	int slopeKind;
	for (int i = run->firstRow; i <= run->lastRow; ++i, ++row)
	{
		int kind = 0;
		int start, end, step;
		if (forward)
		{
			start = rows[i].first;
			end = rows[i].last;
			step = 1;
		}
		else
		{
			start = rows[i].last;
			end = rows[i].first;
			step = -1;
		}
		end += step;
		for (int j = start; j != end; j += step, ++tileIndex)
		{
			run->tiles.push_back(tNetworkTile_00632060());
			tNetworkTile_00632060 &tile = run->tiles.back();
			const tPatternTile_00632060 &source = pattern->tiles[tileIndex];
			tile.networkFlags = source.networkFlags;
			tile.x = cells[j].x;
			tile.z = cells[j].z;
			tile.occupantType = 0;
			tile.pieceId = source.pieceId;
			tile.rotation = (source.rotation + rotation) & 3;
			tile.baseHeight = run->height + source.heightOffset + element.heightOffset;
			tile.edgeFlags = 0;
			int corner = gFirstCorner_00632060[rotation];
			float nearHeight = pattern->rowHeights[row] + run->height;
			float farHeight = pattern->rowHeights[row + 1] + run->height;
			tile.heights[corner] = nearHeight;
			tile.heights[(corner + 1) & 3] = nearHeight;
			tile.heights[(corner - 2) & 3] = farHeight;
			tile.heights[(corner - 1) & 3] = farHeight;
			if (source.slopeKind != 0 || slopeRow >= 0)
			{
				tile.color.SetAll(1.0f);
				tile.texture = element.slopeTexture;
				tile.edgeFlags = (rotation == 1 || rotation == 3) ? 2 : 1;
				if (source.slopeKind == 1)
					tile.edgeFlags |= 4;
				if (element.width > 1)
				{
					if ((j == start) == (rotation == 0 || rotation == 3))
						tile.edgeFlags |= 8;
					else
						tile.edgeFlags |= 0x10;
				}
				if (source.slopeKind)
					kind = source.slopeKind;
			}
		}
		if (kind)
		{
			if (slopeRow >= 0)
			{
				int columns = element.width;
				int count = row - slopeRow + 1;
				tNetworkTile_00632060 *first = &run->tiles[columns * slopeRow];
				if (slopeKind == 1)
				{
					if (kind == 2)
						ShadeSlope_00632060(first, count, columns, slopeHeight, kind);
					else
						ShadeSlope_00632060(first, count, columns, pillarHeight, 1);
				}
				else if (kind != 2)
				{
					ShadeSlope_00632060(first, count, columns, slopeHeight, 0);
				}
			}
			if (kind == 2 && slopeRow >= 0)
			{
				slopeRow = -1;
			}
			else
			{
				slopeRow = row;
				slopeKind = kind;
			}
		}
	}
}
#pragma code_seg()
// @place 006310F0 ?_M_insert_overflow@?$vector@UtNetworkTile_00632060@@V?$allocator@UtNetworkTile_00632060@@@_STL@@@_STL@@IAEXPAUtNetworkTile_00632060@@ABU3@ABU__false_type@2@I_N@Z
