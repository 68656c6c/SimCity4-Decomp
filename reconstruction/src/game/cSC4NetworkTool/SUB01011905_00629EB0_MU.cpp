#include <vector>

// cSC4NetworkTool_00629EB0::MarkTerrainChangedExistingOccupantsAsNewlySolved (Mac name)
// TODO(layout): the tool's members are only those this function touches.

class cISC4NetworkOccupant
{
public:
	virtual bool QueryInterface(unsigned long iid, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual unsigned long PieceId() const;                  // +0x5c
	virtual unsigned char GetRotation() const;
	virtual bool GetFlip() const;
	virtual unsigned char GetRotationAndFlip() const;       // +0x68
};

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long iid, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
};

class cISC4OccupantManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60_00629EB0(); virtual void vfn_0x64_00629EB0(); virtual void vfn_0x68_00629EB0(); virtual void vfn_0x6c_00629EB0();
	virtual void vfn_0x70_00629EB0(); virtual void vfn_0x74_00629EB0(); virtual void vfn_0x78_00629EB0(); virtual void vfn_0x7c_00629EB0();
	virtual bool GetNetworkOccupant(cIGZUnknown **out, unsigned int x, unsigned int z, int networkType);   // slot 32
};

struct cNetworkCellInfo_00629EB0
{
	char pad_0x00[0x51];
	bool solved;              // +0x51
	char pad_0x52[6];
	float heights[4];         // +0x58
	char pad_0x68[0x40];
	int corners[4];           // +0xA8
	int occupantIndex;        // +0xB8
};

class cSC4VertexHtConstraintSatisfier_00629EB0
{
public:
	bool GetHeight(int vertex, float &height) const;   // 0x0065EB00
};

struct cSolvedOccupant_00629EB0
{
	unsigned long pieceId;
	unsigned char rotationAndFlip;
	unsigned int cell;
};

// The cells on both sides of a vertex along one axis. A vertex on the border of the city has a cell on one side only.
// codegen-only: the two helpers, and the corners as arrays of x and z, are inferred. The binary stores the low z (0x00629F02) and reads
// it back for the row counter (0x00629F2C) although it is still in a register; a point with named members does not give that.
inline void GetCellBefore_00629EB0(int &cell, int vertex)
{
	if (vertex > 0)
		cell = vertex - 1;
	else
		cell = 0;
}
inline void GetCellBehind_00629EB0(int &cell, int vertex, unsigned int cellCount)
{
	if ((unsigned int)vertex < cellCount)
		cell = vertex;
	else
		cell = cellCount - 1;
}

class cSC4NetworkTool_00629EB0
{
public:
	cNetworkCellInfo_00629EB0 *GetCellInfo_00629EB0(unsigned int cell);   // 0x00633220
	// 0x00624B70 (inlined here)
	bool GetNetworkOccupant(unsigned int x, unsigned int z, int type, void **out)
	{
		if (x < cellsX && z < cellsZ)
		{
			cIGZUnknown *found = 0;
			if (occupantManager->GetNetworkOccupant(&found, x, z, type))
			{
				bool ok = found->QueryInterface(0xa821ef94, out);
				if (found)
					found->Release();
				return ok;
			}
			if (found)
				found->Release();
		}
		return false;
	}
	void MarkTerrainChangedExistingOccupantsAsNewlySolved(const std::vector<unsigned int> &vertices);

	char pad_0x00[0x48];
	cISC4OccupantManager *occupantManager;     // +0x48
	char pad_0x4c[0x98 - 0x4c];
	std::vector<cSolvedOccupant_00629EB0> solved;        // +0x98
	char pad_0xa4[0x124 - 0xa4];
	cSC4VertexHtConstraintSatisfier_00629EB0 vertexHeights;               // +0x124
	char pad_0x125[0x240 - 0x125];
	unsigned int cellsX;                        // +0x240
	unsigned int cellsZ;                        // +0x244
	unsigned int stride;                        // +0x248
	char pad_0x24c[0x364 - 0x24c];
	int networkType;                            // +0x364
};

#pragma code_seg(".text$00629EB0")
void cSC4NetworkTool_00629EB0::MarkTerrainChangedExistingOccupantsAsNewlySolved(const std::vector<unsigned int> &vertices)
{
	std::vector<unsigned int>::const_iterator it = vertices.begin();
	std::vector<unsigned int>::const_iterator end = vertices.end();
	for (; it != end; ++it)
	{
		unsigned int vertex = *it;
		int x = vertex % stride;
		int z = vertex / stride;
		int low[2], high[2];   // x, z
		GetCellBefore_00629EB0(low[0], x);
		GetCellBefore_00629EB0(low[1], z);
		GetCellBehind_00629EB0(high[0], x, cellsX);
		GetCellBehind_00629EB0(high[1], z, cellsZ);
		for (int cz = low[1]; cz <= high[1]; ++cz)
		{
			for (int cx = low[0]; cx <= high[0]; ++cx)
			{
				unsigned int key = (cz << 16) + cx;
				cNetworkCellInfo_00629EB0 *info = GetCellInfo_00629EB0(key);
				if (info && info->occupantIndex < 0 && info->solved)
				{
					cISC4NetworkOccupant *occupant = 0;
					GetNetworkOccupant(cx, cz, networkType, (void **)&occupant);
					cSolvedOccupant_00629EB0 entry;
					entry.pieceId = occupant->PieceId();
					entry.rotationAndFlip = occupant->GetRotationAndFlip();
					entry.cell = key;
					info->occupantIndex = solved.size();
					for (int i = 0; i < 4; ++i)
						vertexHeights.GetHeight(info->corners[i], info->heights[i]);
					solved.push_back(entry);
					if (occupant)
						occupant->Release();
				}
			}
		}
	}
}
#pragma code_seg()
