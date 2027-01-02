#ifndef SC4_CSC4STATICFLORADATA_H
#define SC4_CSC4STATICFLORADATA_H
// cSC4StaticFloraData: what the exemplar of a flora type says (0x178 bytes). The name of the class and of Release() are those of the Mac builds
// (names/mac64_pairs.tsv), the names of the members are ours. cSC4FloraSimulator::AddStaticFloraData() 0x006B12D0 fills them from the properties
// named below, MakeDefaultStaticFloraData() 0x006B0220 sets the values for an exemplar without them.
#include <vector>
#include "cISCResExemplar.h"
#include "cRZAutoRefCount.h"
#include "gzcom.h"

class cSC4StaticFloraData
{
public:
	cSC4StaticFloraData() : seedFactor(0.0f), refCount(0) {}   // expanded in 0x006B12D0 and 0x006B2960

	uint32_t AddRef() { return ++refCount; }
	uint32_t Release();                        // 0x00472C70

	uint32_t type;                             // +0x000, property 0x00000021
	uint32_t nextClusterType;                  // +0x004, property 0x2A0348BA: what two of this type become when they merge (0x006B0DA0)
	uint32_t firstClusterType;                 // +0x008, the smallest type of that chain (0x006B3570); its seeds are dropped
	bool isAquatic;                            // +0x00c, set if there is a property 0xEA346888: may stand below the sea level
	// The 14 values of property 0x083DC35B. Ages are in days.
	float adultAge;                            // +0x010
	float seedingAge;                          // +0x014
	float seedingInterval;                     // +0x018
	float seedCount;                           // +0x01c
	float seedDistance;                        // +0x020
	float deathAge;                            // +0x024
	float removalAge;                          // +0x028
	float maxSlope;                            // +0x02c, compared with 1 - y of the normal of the terrain
	float minScore;                            // +0x030, dies below it and does not seed
	float seedFactor;                          // +0x034, seeds grow more easily with a higher value (0x006B0980)
	float unknown_0x38;
	float unknown_0x3c;
	float radius;                              // +0x040, of the space that it needs
	float height;                              // +0x044
	float mergeRadius;                         // +0x048, property 0x2A0348BB: merges with others this near
	float mergeHeight;                         // +0x04c, property 0x2A0348BC
	uint8_t scores[16][16];                    // +0x050, property 0x083DC487: how well it grows, 255 = 1.0; by elevation and moisture
	uint32_t unknown_0x150;                    // property 0x083DE16F
	std::vector<uint32_t> families;            // +0x154, property 0xA8F149C5
	int64_t unknown_0x160;                     // property 0x49CAC341
	cRZAutoRefCount<cISCResExemplar> exemplar; // +0x168
	uint8_t flags;                             // +0x16c, 1: not chosen by the game itself (property 0xE9D117C3); 2, 4: both set at first, then one of them by property 0x6A37EBB6
	int32_t refCount;                          // +0x170, signed: Release() compares it so

	struct CheckLayout;
};

struct cSC4StaticFloraData::CheckLayout
{
	typedef char Size[sizeof(cSC4StaticFloraData) == 0x178 ? 1 : -1];
};

#endif
