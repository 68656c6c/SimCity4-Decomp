#ifndef SC4_CSC4OCCUPANT_H
#define SC4_CSC4OCCUPANT_H
// cSC4Occupant (0x34 bytes): base of everything that stands or moves in the city. SC4000/SC4Lib/source/SC4Occupant.cpp in the Mac builds, which give the
// names of the functions; signatures are those of the interface header.
// Order of the virtual functions: class tables 0x00AA41D8 (34 slots), 0x00AA41BC (cIGZSerializable), 0x00AA4158 and 0x00AA4140 (cSCExemplarPropertyHolder).
// Names of the fields are ours. They are shown by the constructor and the functions named beside them.
#include <stddef.h>
#include "cIGZSerializable.h"
#include "cISC4Occupant.h"
#include "cSCPropertyHolder.h"

class cSC4Occupant : public cISC4Occupant, public cIGZSerializable, public cSCExemplarPropertyHolder
{
public:
	cSC4Occupant();   // 0x005E9220

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005E89C0
	virtual uint32_t AddRef();   // 0x005E89B0
	virtual uint32_t Release();   // 0x005E8DF0

	// cISC4Occupant
	virtual bool Init();   // 0x005E8C90
	virtual bool Shutdown();   // 0x005E8980
	virtual bool IsInitialized();   // 0x00458A40
	virtual cISCPropertyHolder *AsPropertyHolder();   // 0x006C2040
	virtual uint32_t GetType();   // 0x006BDD80
	virtual void GetPosition(cS3DVector3 *position);   // 0x005E8A20
	virtual void SetPosition(const cS3DVector3 *position);   // 0x00648F10
	virtual void GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner);   // 0x005E8A40
	virtual bool GetBoundingCityCells(SC4Rect<int32_t> &cells);   // 0x005E8E20
	virtual uint32_t SetRemovalFlags(uint32_t flags);   // 0x005E8A60
	virtual uint32_t UnsetRemovalFlags(uint32_t flags);   // 0x005E8AA0
	virtual bool CanRemove(uint32_t flags);   // 0x005E8AE0
	virtual bool PostOccupantMessage(uint32_t message, uint32_t data);   // 0x005E9010
	virtual uint32_t GetHighlight();   // 0x00458A50
	virtual bool SetHighlight(uint32_t highlight, bool sendMessage);   // 0x005E90E0
	virtual uint8_t SetVisibility(bool visible, bool sendMessage);   // 0x005E8B10
	virtual cISC43DPlaceableObject *GetPlaceableObject();   // 0x006AAC50
	virtual cISC43DPlaceableObject *GetOrCreatePlaceableObject();   // 0x005E91C0
	virtual void SetPlaceableObject(cISC43DPlaceableObject *object);   // 0x0078DAF0
	virtual bool IsOccupantGroup(uint32_t group);   // 0x005E92D0
	virtual bool AddOccupantGroup(uint32_t group);   // 0x005E9350
	virtual bool GetOccupantGroups(std::set<uint32_t> &groups);   // 0x005E9410
	virtual bool GetOccupantManagerBBox(uint8_t *box);   // 0x005E8BF0
	virtual bool SetOccupantManagerBBox(uint8_t *box);   // 0x005E8C20
	virtual bool GetLotTag(uint32_t &lotTag);   // 0x005DEB40
	virtual void SetLotTag(uint32_t lotTag);   // 0x00648F10
	virtual uint32_t SetFlag(uint32_t flags);   // 0x005E8B70
	virtual cISC4Occupant *SetAllFlags(uint32_t flags);   // 0x005E8B90
	virtual uint32_t ClearFlag(uint32_t flags);   // 0x005E8BA0
	virtual bool IsFlagSet(uint32_t flags);   // 0x005E8BC0
	virtual uint32_t GetFlags();   // 0x005E8BE0

	// cIGZSerializable. The program has the same Write() and Read() in the table of cSCPropertyHolder. Write() is const in the Mac builds, but not in
	// cIGZSerializable.h, so here it replaces only the one of cIGZSerializable.
	virtual bool Write(cIGZOStream &stream);   // 0x005E8CD0
	virtual bool Read(cIGZIStream &stream);   // 0x005E8D60
	virtual uint32_t GetGZCLSID();   // 0x005E8970

	virtual ~cSC4Occupant();   // 0x005E8C40

	uint32_t occupantType;                        // +0x24, GetType()
	uint8_t occupantManagerBox[4];                // +0x28, GetOccupantManagerBBox(), the first one is 0xff without a box
	uint16_t removalLocks;                        // +0x2c, two counts of a byte each, SetRemovalFlags()
	uint8_t occupantState;                        // +0x2e, 1: initialized (Init()), 2: read from a stream, then Init() sends no message, upper half: GetHighlight()
	uint8_t occupantFlags;                        // +0x2f, GetFlags(); 1: in the occupant manager, 2: in the renderer, 4: visible
	cISC43DPlaceableObject *placeableObject;      // +0x30, GetPlaceableObject()

private:
	struct CheckLayout;
};

struct cSC4Occupant::CheckLayout
{
	typedef char AtOccupantType[offsetof(cSC4Occupant, occupantType) == 0x24 ? 1 : -1];
	typedef char AtRemovalLocks[offsetof(cSC4Occupant, removalLocks) == 0x2c ? 1 : -1];
	typedef char AtPlaceableObject[offsetof(cSC4Occupant, placeableObject) == 0x30 ? 1 : -1];
	typedef char Size[sizeof(cSC4Occupant) == 0x34 ? 1 : -1];
};

#endif
