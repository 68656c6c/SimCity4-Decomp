#include <vector>
#include <list>
#include <math.h>
#pragma intrinsic(fabs)
#define SLOT_00651560(n) virtual void vfn_##n();
struct cS3DVector3
{
	float x, y, z;
};
struct cCellPoint_00651560
{
	int x, z;
	cCellPoint_00651560(int x_, int z_) : x(x_), z(z_) {}
};
class cISC4PowerPoleOccupant
{
public:
	SLOT_00651560(0x00)
	virtual void AddRef();                                       // +0x04
	virtual void Release();                                      // +0x08
	SLOT_00651560(0x0c)
	virtual int GetNumberOfConnections();                        // +0x10
	SLOT_00651560(0x14) SLOT_00651560(0x18)
	virtual class cSC4PowerPoleOccupant_00651560 *GetConnectionOccupant(int index);   // +0x1c
	virtual void GetCell(int &x, int &z);                        // +0x20
	virtual void InsertAllPowerLineOccupants();                  // +0x24
	int field_0x04;
};
class cISC4Occupant
{
public:
	SLOT_00651560(occ_0x00) SLOT_00651560(occ_0x04) SLOT_00651560(occ_0x08)
	virtual bool Init();                                         // +0x0c
	SLOT_00651560(occ_0x10) SLOT_00651560(occ_0x14) SLOT_00651560(occ_0x18) SLOT_00651560(occ_0x1c) SLOT_00651560(occ_0x20)
	virtual void SetPosition(const cS3DVector3 &position);       // +0x24
	SLOT_00651560(occ_0x28) SLOT_00651560(occ_0x2c) SLOT_00651560(occ_0x30) SLOT_00651560(occ_0x34) SLOT_00651560(occ_0x38) SLOT_00651560(occ_0x3c) SLOT_00651560(occ_0x40)
	virtual bool SetHighlight(long type, bool notify);               // +0x44
};
struct cWire_00651560;
class cSC4PowerPoleOccupant_00651560 : public cISC4PowerPoleOccupant, public cISC4Occupant
{
public:
	void AddConnection(cSC4PowerPoleOccupant_00651560 *other, std::vector<cWire_00651560> *wires);   // 0x0064E3E0
	void RemoveConnection(cSC4PowerPoleOccupant_00651560 *other, int);    // 0x0064DA00, erases the connection
	void HideConnection(cSC4PowerPoleOccupant_00651560 *other, bool);     // 0x00649910, only marks it
};
class cISC4PowerLineOccupant
{
public:
	SLOT_00651560(0x00)
	virtual void AddRef();                                       // +0x04
	virtual void Release();                                      // +0x08
	SLOT_00651560(0x0c)
	virtual void SetConnectedPoles(cSC4PowerPoleOccupant_00651560 *first, cSC4PowerPoleOccupant_00651560 *second, bool isPrimary);   // +0x10
	SLOT_00651560(0x14) SLOT_00651560(0x18)
	virtual void SetPreview(bool isPreview);                     // +0x1c
};
class cSC4PowerLineOccupant_00651560 : public cISC4PowerLineOccupant, public cISC4Occupant
{
public:
	cSC4PowerLineOccupant_00651560();                                     // 0x0064A270
	void *operator new(size_t size);                             // 0x0064A2E0
	char pad_0x08[0x58 - 8];
};
struct cWire_00651560                                                     // one line between two poles
{
	int x, z;
	cSC4PowerLineOccupant_00651560 *line;                                 // +0x08
	bool isPrimary;                                              // +0x0c
};
struct cPoleConnection_00651560                                           // the two poles a new pole was put between
{
	cSC4PowerPoleOccupant_00651560 *first, *second;
	bool reconnectFirst, reconnectSecond;                        // +0x08

	// codegen-only: the empty destructor leaves no code; it is inferred from the operand order in both push_back calls on released
	// (0x00651999, 0x00651AE4)
	~cPoleConnection_00651560() {}
};
struct cPoleLink_00651560
{
	int pole;                                                    // index into poles
	int wires;                                                   // index into wireGroups, negative for none
};
struct cPoleInfo_00651560                                                 // 0x30 bytes
{
	int field_0x00;
	unsigned int x, z;                                           // +0x04
	int tile;                                                    // +0x0c
	cSC4PowerPoleOccupant_00651560 *occupant;                             // +0x10
	bool isNew;                                                  // +0x14
	unsigned char directions;                                    // +0x15
	std::vector<cPoleLink_00651560> links;                                // +0x18
	cPoleConnection_00651560 split;                                       // +0x24
};
class cISC4OccupantManager
{
public:
	SLOT_00651560(0x00) SLOT_00651560(0x04) SLOT_00651560(0x08) SLOT_00651560(0x0c) SLOT_00651560(0x10) SLOT_00651560(0x14) SLOT_00651560(0x18) SLOT_00651560(0x1c)
	SLOT_00651560(0x20) SLOT_00651560(0x24) SLOT_00651560(0x28) SLOT_00651560(0x2c) SLOT_00651560(0x30) SLOT_00651560(0x34) SLOT_00651560(0x38) SLOT_00651560(0x3c)
	SLOT_00651560(0x40) SLOT_00651560(0x44) SLOT_00651560(0x48) SLOT_00651560(0x4c)
	virtual void InsertOccupant(cISC4Occupant *occupant, int);   // +0x50
};
class cSC4PowerLineTool_00651560
{
public:
	SLOT_00651560(0x00) SLOT_00651560(0x04) SLOT_00651560(0x08) SLOT_00651560(0x0c) SLOT_00651560(0x10) SLOT_00651560(0x14) SLOT_00651560(0x18) SLOT_00651560(0x1c)
	SLOT_00651560(0x20) SLOT_00651560(0x24) SLOT_00651560(0x28) SLOT_00651560(0x2c) SLOT_00651560(0x30) SLOT_00651560(0x34) SLOT_00651560(0x38) SLOT_00651560(0x3c)
	SLOT_00651560(0x40) SLOT_00651560(0x44)
	virtual void DrawNetworkLine(const cCellPoint_00651560 &from, const cCellPoint_00651560 &to, int, int networkType);   // +0x48
	void ComputePolePosition_00651560(int x, int z, cS3DVector3 &position);   // 0x0064EFE0
	void LinkPoles_00651560(cPoleInfo_00651560 *first, cPoleInfo_00651560 *second, int wires);  // 0x0064FB40
	void CreatePowerPole_00651560(cPoleInfo_00651560 *pole);                       // 0x00650140
	void ReleasePoleInfos_00651560();                                         // 0x006505D0
	void DeterminePolePositions_00651560();                               // 0x00650840
	void PlacePoles(bool reconnect);

	char pad_0x04[0x48 - 4];
	cISC4OccupantManager *occupantManager;                       // +0x48
	char pad_0x4c[0x50 - 0x4c];
	bool placing;                                                // +0x50, the poles are really built (name inferred)
	char pad_0x51[0x70 - 0x51];
	int field_0x70;
	int field_0x74;
	int field_0x78;
	char pad_0x7c[0x35c - 0x7c];
	int networkType;                                             // +0x35c
	char pad_0x360[0x36c - 0x360];
	std::vector<cPoleInfo_00651560> poles;                                // +0x36c
	std::vector<std::vector<cWire_00651560> > wireGroups;                 // +0x378
	char pad_0x384[0x38c - 0x384];
	std::list<cSC4PowerPoleOccupant_00651560 *> newPoles;                 // +0x38c
	std::list<cSC4PowerPoleOccupant_00651560 *> reusedPoles;              // +0x390
	std::list<cPoleConnection_00651560> splitConnections;                 // +0x394
	std::vector<std::vector<unsigned long> > crossings;          // +0x398, tiles where poles must be linked
	// unsigned long is inferred: erase at 0x00650250 is neither the copy named for int, long nor unsigned int; the binary shows only 4 byte elements
};
#pragma code_seg(".text$00651560")
void cSC4PowerLineTool_00651560::PlacePoles(bool reconnect)
{
	std::vector<cPoleConnection_00651560> released;
	released.clear();
	std::vector<cPoleInfo_00651560>::iterator pole;
	std::vector<cPoleInfo_00651560>::iterator end;
	for (int i = 0, crossingCount = crossings.size(); i < crossingCount; i++)
	{
		std::vector<unsigned long> &tiles = crossings[i];
		std::vector<int> found;
		int count = tiles.size();   // one variable with the number of found poles below (slot 0x20)
		for (int j = 0; j < count; j++)
		{
			pole = poles.begin();
			end = poles.end();
			int tile = tiles[j];
			int index = 0;
			while (pole != end)
			{
				if ((placing || !pole->occupant) && pole->tile == tile)
				{
					found.push_back(index);
					pole = end;
				}
				else
				{
					++pole;
				}
				// codegen-only: both arms are the same and cl drops the test; it only counts index once more, which keeps this in memory
				// (0x0065160C) while a = 0 stays in front of the jle at 0x00651734. The binary shows no trace of it.
				if (pole != end)
					index++;
				else
					index++;
			}
		}
		count = found.size();
		for (int a = 0; a < count; a++)
		{
			int first = found[a];
			for (int b = 0; b < count; b++)
			{
				int second = found[b];
				if (fabsf((float)poles[first].x - (float)poles[second].x) + fabsf((float)poles[first].z - (float)poles[second].z) == 1.0f)
					LinkPoles_00651560(&poles[first], &poles[second], -1);
			}
		}
	}
	crossings.clear();
	for (std::vector<cPoleInfo_00651560>::iterator created = poles.begin(), createdEnd = poles.end(); created != createdEnd; ++created)
		CreatePowerPole_00651560(&*created);

	for (pole = poles.begin(), end = poles.end(); pole != end; ++pole)
	{
		cPoleConnection_00651560 connection;
		int x1 = -1, z1 = -1, x2 = -1, z2 = -1;
		if (pole->split.first)
			pole->split.first->GetCell(x1, z1);
		if (pole->split.second)
			pole->split.second->GetCell(x2, z2);
		if (pole->split.first)
		{
			if (pole->split.second)
			{
				if (placing)
					pole->split.first->RemoveConnection(pole->split.second, 0);
				else
					pole->split.first->HideConnection(pole->split.second, false);
			}
			if (pole->split.reconnectFirst)
			{
				connection.first = pole->split.first;
				connection.second = pole->occupant;
				pole->split.first->AddRef();
				pole->occupant->AddRef();
				released.push_back(connection);
			}
		}
		if (pole->split.second)
		{
			if (pole->split.first)
			{
				if (placing)
					pole->split.second->RemoveConnection(pole->split.first, 0);
				else
					pole->split.second->HideConnection(pole->split.first, false);
			}
			if (pole->split.reconnectSecond)
			{
				connection.first = pole->split.second;
				connection.second = pole->occupant;
				pole->split.second->AddRef();
				pole->occupant->AddRef();
				released.push_back(connection);
			}
		}
		if (!placing && pole->split.first && pole->split.second)
		{
			splitConnections.push_back(pole->split);
		}
		else
		{
			if (pole->split.first)
				pole->split.first->Release();
			if (pole->split.second)
				pole->split.second->Release();
		}
		pole->split.first = 0;
		pole->split.second = 0;

		int connectionCount = pole->occupant->GetNumberOfConnections();
		for (std::vector<cPoleLink_00651560>::iterator link = pole->links.begin(), linkEnd = pole->links.end(); link != linkEnd; ++link)
		{
			cPoleInfo_00651560 *other = &poles[link->pole];
			for (int i = 0; i < connectionCount; i++)
			{
				cSC4PowerPoleOccupant_00651560 *connected = pole->occupant->GetConnectionOccupant(i);
				if (connected == other->occupant)
					goto nextLink;
			}
			if (placing)
			{
				std::vector<cWire_00651560> *wiresFrom = 0;
				std::vector<cWire_00651560> *wiresTo = 0;
				// The binary sets cl to 1, clears it when wires < 0 and tests it (0x00651C49). With if (hasWires) alone cl joins
				// both tests to one jl; the shape appears when placing is tested again between them. That second test leaves no
				// code, so it is inferred. SetPreview(!placing) below does read placing again inside this block (0x00651D05).
				bool hasWires = true;
				if (link->wires < 0)
					hasWires = false;
				if (placing && hasWires)
				{
					bool before = pole->z < other->z || (pole->z == other->z && pole->x < other->x);
					std::vector<cWire_00651560> *wires = &wireGroups[link->wires];
					if (before)
						wiresFrom = wires;
					else
						wiresTo = wires;
					for (int i = 0, wireCount = wires->size(); i < wireCount; i++)
					{
						cWire_00651560 &wire = (*wires)[i];
						if (!wire.line)
						{
							cSC4PowerLineOccupant_00651560 *line = new cSC4PowerLineOccupant_00651560;
							line->AddRef();
							line->Init();
							line->SetPreview(!placing);
							if (before)
								line->SetConnectedPoles(pole->occupant, other->occupant, wire.isPrimary);
							else
								line->SetConnectedPoles(other->occupant, pole->occupant, wire.isPrimary);
							cS3DVector3 position;
							ComputePolePosition_00651560(wire.x, wire.z, position);
							line->SetPosition(position);
							wire.line = line;
						}
					}
				}
				pole->occupant->AddConnection(other->occupant, wiresFrom);
				other->occupant->AddConnection(pole->occupant, wiresTo);
			}
		nextLink:;
		}
	}
	if (placing)
	{
		for (pole = poles.begin(); pole != end; ++pole)
		{
			for (std::vector<cPoleLink_00651560>::iterator link = pole->links.begin(), linkEnd = pole->links.end(); link != linkEnd; ++link)
			{
				if (link->wires > 0)
				{
					std::vector<cWire_00651560> &wires = wireGroups[link->wires];   // kept in edi, only its begin is read again (0x00651E40)
					for (int i = 0, wireCount = wires.size(); i < wireCount; i++)
					{
						if (wires[i].line)
						{
							wires[i].line->Release();
							wires[i].line = 0;
						}
					}
				}
			}
		}
	}
	for (pole = poles.begin(), end = poles.end(); pole != end; ++pole)
	{
		if (pole->isNew)
			occupantManager->InsertOccupant(pole->occupant, 0);
		if (placing)
		{
			// codegen-only: both values are the same and cl drops the test; it only adds one integer constant (2, 20, 45, 50 and 62 do the same) to the list
			// that orders the reloads at 0x00651D6B. The binary shows no trace of it.
			((int)&pole->occupant == 50 ? pole->occupant : pole->occupant)->InsertAllPowerLineOccupants();
		}
		else
		{
			pole->occupant->SetHighlight(3, false);
			if (pole->isNew)
				newPoles.push_back(pole->occupant);
			else
				reusedPoles.push_back(pole->occupant);
			pole->occupant->AddRef();
		}
		pole->occupant->Release();
		pole->occupant = 0;
	}
	for (std::vector<cPoleConnection_00651560>::iterator connection = released.begin(); connection != released.end(); ++connection)
	{
		int x1, z1, x2, z2;
		connection->first->GetCell(x1, z1);
		connection->second->GetCell(x2, z2);
		if (!placing)
		{
			connection->first->AddConnection(connection->second, 0);
			connection->second->AddConnection(connection->first, 0);
		}
		else if (reconnect)
		{
			ReleasePoleInfos_00651560();
			wireGroups.clear();
			cCellPoint_00651560 from(x1, z1);
			cCellPoint_00651560 to(x2, z2);
			DrawNetworkLine(from, to, 0, networkType);
			field_0x78 = field_0x70;
			DeterminePolePositions_00651560();
			PlacePoles(false);
		}
		connection->first->Release();
		connection->first = 0;
		connection->second->Release();
		connection->second = 0;
	}
}
#pragma code_seg()
