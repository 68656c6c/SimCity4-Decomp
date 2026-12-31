// cSC4NetworkTool: places the occupant of an elevated network piece, builds the four support columns below it down to the terrain
// and adds the four triangles of every guide segment of the piece.
// The methods and the types of their arguments have the names of the Mac edition; the members are named after their use.
typedef unsigned char uint8_t; typedef unsigned int uint32_t;
#include <vector>
#include <list>
#include <algorithm>
#define SLOT(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

struct cS3DVector2
{
	cS3DVector2() {}
	cS3DVector2(float x_, float y_) : x(x_), y(y_) {}
	float x, y;
};
struct cS3DVector3
{
	cS3DVector3() {}
	cS3DVector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	float x, y, z;
};

// One object, not three locals: in the original's frame bottom, center and top lie in this order at esp+0x18, although
// separate locals would be laid out by their number of uses (top before center), and nothing later in the function shares
// their 20 bytes, so the object is declared at the top level of the function. Its real name is not known.
struct tColumnExtent
{
	float bottom;
	cS3DVector3 center;
	float top;
};
struct cTriangleIndices { long a, b, c; };

class cISC4Occupant
{
public:
	SLOT(00)
	virtual uint32_t AddRef();                                       // +0x04
	virtual uint32_t Release();                                      // +0x08
	SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
	virtual void GetPosition(cS3DVector3 *position);                 // +0x20
};
class cISC4NetworkOccupant
{
public:
	SLOT(00)
	virtual uint32_t AddRef();                                       // +0x04
	virtual uint32_t Release();                                      // +0x08
	SLOT(0c) SLOT4(1) SLOT(20) SLOT(24)
	virtual void SetNetworkFlag(uint32_t flag);                      // +0x28
	virtual void ClearNetworkFlag(uint32_t flag);                    // +0x2c
	virtual uint32_t GetNetworkFlag();                              // +0x30
	SLOT(34) SLOT(38) SLOT(3c) SLOT(40) SLOT(44)
	virtual void vfn_0x48(int value);                                // +0x48
	SLOT(4c) SLOT4(5) SLOT4(6) SLOT(70) SLOT(74)
	virtual void SetQuadDraw(int id, uint8_t rotation);                 // +0x78
	virtual void AddPart(const cS3DVector3 *vertices, const float *texCoords, const cTriangleIndices &indices, uint32_t texture);   // +0x7c
	SLOT4(8) SLOT4(9) SLOT4(a) SLOT4(b)
	virtual cISC4Occupant *AsOccupant();                             // +0xc0
	SLOT(c4) SLOT(c8) SLOT(cc) SLOT4(d) SLOT4(e) SLOT4(f) SLOT(100) SLOT(104) SLOT(108) SLOT(10c)
	virtual void vfn_0x110(float height);                            // +0x110
};
class cISCPropertyHolder
{
public:
	SLOT4(0) SLOT4(1) SLOT(20)
	virtual int HasProperty(uint32_t id);                            // +0x24
};
class cISC4PieceExemplar
{
public:
	SLOT(00) SLOT(04)
	virtual uint32_t Release();                                      // +0x08
	SLOT(0c) SLOT(10) SLOT(14) SLOT(18)
	virtual cISCPropertyHolder *AsPropertyHolder();                  // +0x1c
};
class cISTETerrain
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2)
	virtual float GetVertexAltitude(uint32_t vertex);                // +0x30
	SLOT(34) SLOT(38) SLOT(3c) SLOT4(4) SLOT4(5) SLOT4(6) SLOT(70) SLOT(74)
	virtual float GetAltitude(float x, float z);                     // +0x78
};
class cISC4OccupantFilter;
class cISC4OccupantRules
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4)
	virtual bool vfn_0x50(cISC4Occupant *occupant, int value);       // +0x50
};
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T **AsPP() { return &p; }
	T *p;
};

struct tPieceSegment            // 32 bytes
{
	cS3DVector3 from, to;
	float halfHeight;
	uint32_t texture;
};
struct tBridgePiece
{
	int kind, field_0x04, field_0x08, id;
	uint8_t rotation;
	char pad_0x11[0x13];
	float height, columnHeight; // 0x24
	char pad_0x2c[0x14];
	bool hasProps;              // 0x40
	std::vector<tPieceSegment> segments;   // 0x44
};
struct cSC4NetworkCellInfo
{
	char pad_0x00[0x54];
	bool field_0x54;
	char pad_0x55[3];
	float cornerHeights[4];     // 0x58
	char pad_0x68[0x40];
	uint32_t vertices[4];       // 0xa8
};
struct cSC4NetworkBridgeTypeInfo
{
	char pad_0x00[0x80];
	float *columnOffsets;     // 0x80, by rotation
	char pad_0x84[8];
	float *columnOffsetsKind1; // 0x8c
	char pad_0x90[0x40];
	float baseHeight;           // 0xd0
};

class cSC4NetworkTool
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT4(7) SLOT4(8) SLOT4(9) SLOT4(a) SLOT4(b) SLOT4(c)
	SLOT(d0) SLOT(d4)
	virtual void CreateNetworkOccupant(cSC4NetworkCellInfo *cell, cISC4NetworkOccupant **occupant, uint32_t *key, uint32_t type);   // +0xd8

	void InsertBridgePiece(tBridgePiece *piece, cSC4NetworkCellInfo *cell, cSC4NetworkBridgeTypeInfo *rules, std::list<cISC4NetworkOccupant *> *created);
	void SetExemplarForOccupant(cISC4NetworkOccupant *occupant, int id, const cS3DVector3 *offset, uint8_t rotation, int index);    // 0x00624860
	cISC4PieceExemplar *GetOccupantExemplar(int id, int index);              // 0x006244B0
	void AddSuspendedBridgeStructures(cISC4NetworkOccupant *occupant, tBridgePiece *piece, cSC4NetworkCellInfo *cell, cSC4NetworkBridgeTypeInfo *rules);    // 0x0062DF30
	void ClearNetworkOccsFromCell(int x, int z, cISC4OccupantFilter *filter);                      // 0x006272F0
	static void AddSupportColumnToOccupant(cISC4NetworkOccupant *occupant, const cS3DVector3 *top, const cS3DVector3 *bottom, bool reversed);   // 0x00643B70

	char pad_0x04[0x40];
	cISTETerrain *terrain;               // 0x44
	cISC4OccupantRules *occupantRules;   // 0x48
	int field_0x4c;
	bool field_0x50;
	char pad_0x51[0x1b7];
	int field_0x208;
	char pad_0x20c[0x158];
	cISC4OccupantFilter *field_0x364;
};

#pragma code_seg(".text$0062EEB0")
void cSC4NetworkTool::InsertBridgePiece(tBridgePiece *piece, cSC4NetworkCellInfo *cell, cSC4NetworkBridgeTypeInfo *rules, std::list<cISC4NetworkOccupant *> *created)
{
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;
	uint32_t key[12];
	CreateNetworkOccupant(cell, occupant.AsPP(), key, 0x49cc1bcd);
	cS3DVector3 position;
	occupant->AsOccupant()->GetPosition(&position);
	cS3DVector3 offset;
	offset.y = piece->height - position.y;
	offset.z = 0.0f;
	offset.x = 0.0f;
	SetExemplarForOccupant(occupant, piece->id, &offset, piece->rotation, 0);
	occupant->SetQuadDraw(piece->id, piece->rotation);
	occupant->ClearNetworkFlag(0x2000000);
	occupant->ClearNetworkFlag(0x4000000);
	occupant->SetNetworkFlag(0x8000000);
	if (occupant->GetNetworkFlag() & 0x10000000)
		occupant->ClearNetworkFlag(0x4000);
	else
		occupant->SetNetworkFlag(0x4000);

	cISC4PieceExemplar *exemplar = GetOccupantExemplar(piece->id, 0);
	if (exemplar)
	{
		if (!exemplar->AsPropertyHolder()->HasProperty(0xabe1b5a3))
		{
			occupant->vfn_0x110(*std::min_element(cell->cornerHeights, cell->cornerHeights + 4) - rules->baseHeight);
		}
		exemplar->Release();
	}

	tColumnExtent column;
	if (piece->columnHeight >= 0.0f)
	{
		occupant->AsOccupant()->GetPosition(&column.center);
		int firstCorner = piece->rotation * 8;
		column.top = column.center.y - piece->columnHeight;
		column.bottom = 3.4028235e38f;
		for (int i = 0; i < 4; ++i)
		{
			float altitude = terrain->GetVertexAltitude(cell->vertices[i]);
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
				if (piece->kind == 1)
				{
					const float *corner = &rules->columnOffsetsKind1[firstCorner + i * 2];
					high[i].x = column.center.x + corner[0];
					high[i].z = column.center.z + corner[1];
				}
				else
				{
					const float *corner = &rules->columnOffsets[firstCorner + i * 2];
					high[i].x = column.center.x + corner[0];
					high[i].z = column.center.z + corner[1];
				}
				high[i].y = column.top;
				low[i].x = high[i].x;
				low[i].y = column.bottom;
				low[i].z = high[i].z;
			}
			float ground = terrain->GetAltitude(column.center.x, column.center.z);
			if ((low[0].y + low[1].y + low[2].y + low[3].y) * 0.25f < ground)
			{
				for (int i = 0; i < 4; ++i)
				{
					middle[i].x = low[i].x;
					middle[i].z = low[i].z;
				}
				for (int i = 0; i < 4; ++i)
					middle[i].y = std::min<float>(high[i].y, ground - 0.01);
				if ((high[0].y + high[1].y + high[2].y + high[3].y) * 0.25f > ground)
					AddSupportColumnToOccupant(occupant, high, middle, false);
				AddSupportColumnToOccupant(occupant, middle, low, false);
			}
			else
			{
				AddSupportColumnToOccupant(occupant, high, low, false);
			}
		}
	}

	if (piece->hasProps)
		AddSuspendedBridgeStructures(occupant, piece, cell, rules);

	if (!piece->segments.empty())
	{
		for (std::vector<tPieceSegment>::iterator segment = piece->segments.begin(), end = piece->segments.end(); segment != end; ++segment)
		{
			tPieceSegment &s = *segment;
			cS3DVector3 vertices[4];
			cTriangleIndices triangles[4];
			float texCoords[8];
			// y before x: found by trial (30 forms); decides only the order of the two operands of the sums
			vertices[0].y = s.from.y + s.halfHeight;
			vertices[0].x = s.from.x;
			vertices[0].z = s.from.z;
			vertices[1].x = s.from.x;
			vertices[1].y = s.from.y - s.halfHeight;
			vertices[1].z = s.from.z;
			vertices[2].x = s.to.x;
			vertices[2].y = s.to.y - s.halfHeight;
			vertices[2].z = s.to.z;
			vertices[3].x = s.to.x;
			vertices[3].y = s.to.y + s.halfHeight;
			vertices[3].z = s.to.z;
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
			occupant->AddPart(vertices, texCoords, triangles[0], s.texture);
			occupant->AddPart(vertices, texCoords, triangles[1], s.texture);
			occupant->AddPart(vertices, texCoords, triangles[2], s.texture);
			occupant->AddPart(vertices, texCoords, triangles[3], s.texture);
		}
	}

	if (field_0x50)
		ClearNetworkOccsFromCell(piece->field_0x04, piece->field_0x08, field_0x364);
	occupant->vfn_0x48(1);
	if (occupantRules)
		cell->field_0x54 = occupantRules->vfn_0x50(occupant->AsOccupant(), field_0x208);
	if (created)
	{
		occupant->AsOccupant()->AddRef();
		created->push_back(occupant);
	}
}
#pragma code_seg()
