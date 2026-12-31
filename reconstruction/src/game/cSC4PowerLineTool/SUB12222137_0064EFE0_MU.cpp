// cSC4PowerLineTool::DeterminePolePositions: decides where the poles of a dragged power line stand, and the helpers it needs visible.
#include <vector>
#include <math.h>
#include <stdlib.h>
#pragma intrinsic(abs)
#include "cS3DVector3.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISTETerrain.h"
#define SLOT(n) virtual void vfn_##n();
extern float gZeroComponent_00B467F0;                            // 0.0f, start value of a vector's parts
// The shared LengthSquared() adds from left to right; here the sum of y and z comes first.
__forceinline float LengthSquared(const cS3DVector3 &v) { return v.x * v.x + (v.y * v.y + v.z * v.z); }

struct tCell { uint32_t x, z; };                                 // unsigned: 0x00651560 converts pole cells as unsigned
struct tPathStep { uint32_t firstCell, lastCell; int field_0x08; };   // range of cells of one step of the dragged path

class cIPowerLine
{
public:
	SLOT(0x00) SLOT(0x04)
	virtual void Release();                                      // +0x08
	virtual void GetConnectedPoles(cISC4PowerPoleOccupant *&first, cISC4PowerPoleOccupant *&second, bool &isPrimary);   // +0x0c
};
class cSC4PowerLineOccupant;
struct cWire                                                     // one line between two poles
{
	uint32_t x, z;
	cSC4PowerLineOccupant *line;                                 // +0x08
	bool isPrimary;                                              // +0x0c
	cWire(uint32_t x_, uint32_t z_, cSC4PowerLineOccupant *line_, bool isPrimary_) : x(x_), z(z_), line(line_), isPrimary(isPrimary_) {}
	cWire(const cWire &other) : x(other.x), z(other.z), line(other.line), isPrimary(other.isPrimary) {}
};
struct cPoleConnection                                           // the two poles a new pole is put between
{
	cISC4PowerPoleOccupant *first, *second;
	bool reconnectFirst, reconnectSecond;                        // +0x08
	bool operator==(const cPoleConnection &other) const
	{
		return first == other.first && second == other.second && reconnectFirst == other.reconnectFirst && reconnectSecond == other.reconnectSecond;
	}
};
struct cPoleLink
{
	int pole;
	int wires;
};
struct cPoleInfo                                                 // 0x30 bytes
{
	int field_0x00;
	uint32_t x, z;                                               // +0x04
	int tile;                                                    // +0x0c
	cISC4PowerPoleOccupant *occupant;                             // +0x10
	bool isNew;                                                  // +0x14
	unsigned char directions;                                    // +0x15
	std::vector<cPoleLink> links;                                // +0x18
	cPoleConnection split;                                       // +0x24
};
class cISC43DRender
{
public:
	SLOT(0x00) SLOT(0x04) SLOT(0x08) SLOT(0x0c) SLOT(0x10) SLOT(0x14) SLOT(0x18) SLOT(0x1c)
	SLOT(0x20) SLOT(0x24) SLOT(0x28) SLOT(0x2c) SLOT(0x30) SLOT(0x34) SLOT(0x38) SLOT(0x3c)
	SLOT(0x40) SLOT(0x44) SLOT(0x48) SLOT(0x4c) SLOT(0x50) SLOT(0x54) SLOT(0x58) SLOT(0x5c)
	SLOT(0x60) SLOT(0x64) SLOT(0x68) SLOT(0x6c) SLOT(0x70) SLOT(0x74) SLOT(0x78) SLOT(0x7c)
	SLOT(0x80) SLOT(0x84) SLOT(0x88) SLOT(0x8c) SLOT(0x90) SLOT(0x94) SLOT(0x98) SLOT(0x9c)
	SLOT(0xa0) SLOT(0xa4) SLOT(0xa8) SLOT(0xac) SLOT(0xb0) SLOT(0xb4) SLOT(0xb8) SLOT(0xbc)
	SLOT(0xc0) SLOT(0xc4) SLOT(0xc8) SLOT(0xcc) SLOT(0xd0) SLOT(0xd4) SLOT(0xd8) SLOT(0xdc)
	SLOT(0xe0) SLOT(0xe4) SLOT(0xe8) SLOT(0xec) SLOT(0xf0)
	virtual bool PickTerrain(const cS3DVector3 &origin, const cS3DVector3 &direction, cS3DVector3 &hit, int, int);   // +0xf4
};
extern cISC43DRender *gRenderer;                                 // 0x00B43DD0

class cSC4PowerLineTool
{
public:
	void ComputePolePosition(int x, int z, cS3DVector3 &position);   // 0x0064EFE0
	bool IsPairSplit(const cPoleConnection &connection);         // 0x0064F170 (Mac name probably IntersectionIsInList)
	bool HasPoleAtCellOf(cISC4PowerPoleOccupant *occupant);      // 0x0064F1D0 (Mac name probably PoleIsInList)
	int GetPrimaryCell(int step, int bend);                      // 0x0064F230
	static bool FindPoleOccupant(int x, int z, cISC4PowerPoleOccupant *&pole);   // 0x0064FFE0
	bool FindLineAtCell(int x, int z, cIPowerLine **line);       // 0x0064FBF0, does not use this
	int GetCellUse(int x, int z);                                // 0x0064FD00: 0 free, 1 water, 2 network, 3 blocked
	void ReleasePoleInfos();                                         // 0x006505D0
	void PlacePole(int tile, bool linkToPrevious, int wires, const cPoleConnection &split);   // 0x00650760
	void LinkPoles(cPoleInfo *first, cPoleInfo *second, int wires);   // 0x0064FB40
	void DeterminePolePositions();

	char pad_0x00[0x44];
	cISTETerrain *terrain;                                       // +0x44
	void *occupants;                                             // +0x48
	char pad_0x4c[0x54 - 0x4c];
	std::vector<tPathStep> steps;                                // +0x54
	std::vector<tCell> cells;                                    // +0x60
	char pad_0x6c[0x74 - 0x6c];
	int field_0x74;
	int stepCount;                                               // +0x78
	char pad_0x7c[0x118 - 0x7c];
	std::vector<tCell> bends;                                    // +0x118
	char pad_0x124[0x20c - 0x124];
	uint32_t errorCode;                                          // +0x20c
	char pad_0x210[0x36c - 0x210];
	std::vector<cPoleInfo> poles;                                // +0x36c
	std::vector<std::vector<cWire> > wireGroups;                 // +0x378
	int wireCount;                                               // +0x384
	int poleCount;                                               // +0x388
	char pad_0x38c[0x3a4 - 0x38c];
	uint32_t maxPoleDistance;                                    // +0x3a4, in cells
	float poleHeight;                                            // +0x3a8
};

// Visible callee body: DeterminePolePositions drops the store of target.y although
// ComputePolePosition got the vector's address, so cl saw this body.
#pragma code_seg(".text$0064EFE0")
void cSC4PowerLineTool::ComputePolePosition(int x, int z, cS3DVector3 &position)
{
	float cellSize = terrain->CellWidth();
	float highest = -3.4028235e38f;
	position.x = (x + 0.5f) * cellSize;
	position.z = (z + 0.5f) * cellSize;
	if (terrain->CellHasWater(x, z))
	{
		position.y = terrain->GetWaterLevel(position.x, position.z) + 0.5f;
		return;
	}
	float altitudes[4];
	terrain->GetCellCornerAltitudes(x, z, altitudes);
	for (int i = 0; i < 4; ++i)
	{
		if (altitudes[i] > highest)
			highest = altitudes[i];
	}
	position.y = highest + 0.5f;
}

#pragma code_seg(".text$0064F170")
bool cSC4PowerLineTool::IsPairSplit(const cPoleConnection &connection)
{
	for (std::vector<cPoleInfo>::iterator pole = poles.begin(); pole != poles.end(); ++pole)
	{
		if (pole->split == connection)
			return true;
	}
	return false;
}

#pragma code_seg(".text$0064F1D0")
bool cSC4PowerLineTool::HasPoleAtCellOf(cISC4PowerPoleOccupant *occupant)
{
	if (!occupant)
		return false;
	int x, z;
	occupant->GetCell(x, z);
	for (std::vector<cPoleInfo>::iterator pole = poles.begin(); pole != poles.end(); ++pole)
	{
		if ((int)pole->x == x || (int)pole->z == z)
			return true;
	}
	return false;
}

#pragma code_seg(".text$0064F230")
int cSC4PowerLineTool::GetPrimaryCell(int step, int bend)
{
	const tPathStep *pathStep = &steps[step];
	int first = pathStep->firstCell;
	int last = pathStep->lastCell;
	if (field_0x74 != 0 && step < field_0x74)
		return first;
	const tCell *corner = &bends[bend];
	int cornerX = corner->x;
	int cornerZ = corner->z;
	for (int i = first; i <= last; i++)
	{
		const tCell *cell = &cells[i];
		if (abs(cornerX - (int)cell->x) == abs(cornerZ - (int)cell->z))
			return i;
	}
	return -1;
}

// 0x00650760 (integrated on its own), expanded here
inline void cSC4PowerLineTool::PlacePole(int tile, bool linkToPrevious, int wires, const cPoleConnection &split)
{
	cPoleInfo pole;
	int x = cells[tile].x;
	int z = cells[tile].z;
	pole.tile = tile;
	pole.x = x;
	pole.z = z;
	pole.split = split;
	int index = poles.size();
	pole.directions = 0;
	pole.occupant = 0;
	pole.field_0x00 = index;
	poles.push_back(pole);
	if (linkToPrevious && index)
		LinkPoles(&poles[index] - 1, &poles[index], wires);
}

#pragma code_seg(".text$00650840")
void cSC4PowerLineTool::DeterminePolePositions()
{
	cS3DVector3 lastPosition(gZeroComponent_00B467F0);
	int lastPoleStep = -1;
	int lastFreeCell = -1;
	int cornerCell = -1;
	int lastFreeStep = 0;
	bool addPole = false;
	bool linkToPrevious = false;
	int polesSinceWater = 0;
	std::vector<cWire> wires;
	cPoleConnection split;
	int bendCount = bends.size();
	int bendIndex = 0;

	wireCount = 0;
	split.first = 0;
	split.second = 0;
	ReleasePoleInfos();
	wireGroups.clear();

	int cornerStep = field_0x74;
	if (cornerStep < stepCount && cornerStep > 0)
	{
		for (int i = steps[cornerStep].firstCell; i <= steps[cornerStep].lastCell; ++i)
		{
			if (bends.empty() || cells[i].x == bends[0].x || cells[i].z == bends[0].z)
			{
				cornerCell = i;
				break;
			}
		}
	}

	for (int step = 0; step < stepCount; ++step)
	{
		const tPathStep &pathStep = steps[step];
		int lastCell = pathStep.lastCell;
		int primaryCell = GetPrimaryCell(step, bendIndex);
		for (int cell = pathStep.firstCell; cell <= lastCell; ++cell)
		{
			int x = cells[cell].x;
			int z = cells[cell].z;
			int use = GetCellUse(x, z);
			bool addWire = true;
			bool isPrimary = cell == primaryCell;
			bool atBend = false;
			if (cell == cornerCell)
			{
				addPole = true;
				cornerCell = -1;
				atBend = true;
			}
			if (bendIndex < bendCount)
			{
				if (((int)bends[bendIndex].x == x && (int)bends[bendIndex].z == z) || (step == stepCount - 1 && cell == lastCell))
				{
					addPole = true;
					++bendIndex;
					atBend = true;
				}
			}
			if (isPrimary && linkToPrevious && lastPoleStep >= 0 && step - lastPoleStep >= maxPoleDistance)
			{
				addPole = true;
				atBend = true;
			}

			if (use == 0)
			{
				errorCode = 0;
				lastFreeStep = step;
				lastFreeCell = cell;
				cISC4PowerPoleOccupant *pole;
				if (FindPoleOccupant(x, z, pole))
				{
					if (isPrimary)
					{
						addPole = true;
						pole->Release();
						pole = 0;
					}
				}
				else
				{
					cIPowerLine *line = 0;
					if (FindLineAtCell(x, z, &line))
					{
						cISC4PowerPoleOccupant *first = 0;
						cISC4PowerPoleOccupant *second = 0;
						bool isPrimaryLine;
						line->GetConnectedPoles(first, second, isPrimaryLine);
						split.first = first;
						split.second = second;
						split.reconnectFirst = true;
						split.reconnectSecond = true;
						int fromX, fromZ, toX, toZ;
						split.first->GetCell(fromX, fromZ);
						split.second->GetCell(toX, toZ);
						int directionX, directionZ;
						if (fromX < toX)
						{
							directionX = fromX - toX;
							directionZ = fromZ - toZ;
						}
						else
						{
							directionX = toX - fromX;
							directionZ = toZ - fromZ;
						}
						if (directionX)
							directionX /= abs(directionX);
						if (directionZ)
							directionZ /= abs(directionZ);

						bool discard;
						if (step < field_0x74 && (directionX == 0 || directionZ == 0))
						{
							addPole = true;
							discard = (IsPairSplit(split) || HasPoleAtCellOf(split.first) || HasPoleAtCellOf(split.second)) && !atBend;
							if (discard)
								addPole = false;
						}
						else
							discard = true;
						if (discard)
						{
							split.first->Release();
							split.second->Release();
							split.first = 0;
							split.second = 0;
							split.reconnectFirst = true;
							split.reconnectSecond = true;
						}
						line->Release();
					}
				}

				if (isPrimary && !addPole && cell < steps[stepCount - 1].lastCell && !poles.empty())
				{
					// a pole is needed when the ground hides the next cell from the last pole
					cS3DVector3 target(gZeroComponent_00B467F0);
					cS3DVector3 direction(gZeroComponent_00B467F0);
					cS3DVector3 hit(gZeroComponent_00B467F0);
					ComputePolePosition(cells[cell + 1].x, cells[cell + 1].z, target);
					target.y += poleHeight;
					cS3DVector3 delta = target - lastPosition;
					// Passing the squared length through scale was found by trial (2 of 20 forms fit); it gives lengthSquared its stack slot.
					float scale = LengthSquared(delta);
					float lengthSquared = scale;
					scale = 1.0f / sqrtf(scale);
					direction.x = delta.x * scale;
					direction.y = delta.y * scale;
					direction.z = delta.z * scale;
					if (gRenderer->PickTerrain(lastPosition, direction, hit, 0, 0) && (float)sqrt((double)LengthSquared(hit - lastPosition)) <= (float)sqrt((double)lengthSquared))
						addPole = true;
				}
				if (addPole)
				{
					PlacePole(cell, linkToPrevious, wireGroups.size(), split);
					wireGroups.push_back(wires);
					wires.clear();
					split.first = 0;
					split.second = 0;
					split.reconnectFirst = true;
					split.reconnectSecond = true;
					++polesSinceWater;
					linkToPrevious = true;
					ComputePolePosition(x, z, lastPosition);
					lastPosition.y += poleHeight;
					lastPoleStep = step;
					lastFreeCell = -1;
					addWire = false;
				}
				addPole = false;
			}
			else if (use == 1)
			{
				if (polesSinceWater == 1 && lastFreeCell == -1)
				{
					lastFreeCell = -1;
					polesSinceWater = 0;
					if (!poles.empty() && poles.back().links.empty())
						poles.pop_back();
				}
				else if (lastFreeCell > 0 && linkToPrevious)
				{
					PlacePole(lastFreeCell, linkToPrevious, wireGroups.size(), split);
					wireGroups.push_back(wires);
					wires.clear();
					split.first = 0;
					split.second = 0;
					split.reconnectFirst = true;
					split.reconnectSecond = true;
					polesSinceWater = 0;
					lastFreeCell = -1;
					lastPoleStep = step;
				}
				linkToPrevious = false;
				addPole = true;
				addWire = false;
			}
			else if ((linkToPrevious && lastPoleStep >= 0) || atBend)
			{
				switch (use)
				{
				case 2:
					errorCode = 0xf0000012;
					break;
				case 3:
					errorCode = 0xf0000013;
					break;
				}
				if (use == 2 || atBend)
				{
					if (polesSinceWater == 1 && lastFreeCell == -1)
					{
						polesSinceWater = 0;
						if (!poles.empty())
						{
							cPoleInfo &last = poles.back();
							if (last.links.empty())
							{
								if (last.split.first)
									last.split.first->Release();
								if (last.split.second)
									last.split.second->Release();
								poles.pop_back();
							}
						}
					}
					lastFreeCell = -1;
					addWire = false;
				}
			}
			if (addWire && cell < steps[stepCount - 1].lastCell)
			{
				wires.push_back(cWire(x, z, 0, isPrimary));
				++wireCount;
			}
		}
	}

	if (polesSinceWater == 1 && !poles.empty())
	{
		cPoleInfo &last = poles.back();
		if (last.links.empty())
		{
			if (last.split.first)
				last.split.first->Release();
			if (last.split.second)
				last.split.second->Release();
			poles.pop_back();
		}
	}
	stepCount = lastFreeStep + 1;
	poleCount = poles.size();
}
#pragma code_seg()
