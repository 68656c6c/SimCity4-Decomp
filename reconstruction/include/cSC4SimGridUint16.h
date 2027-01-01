#ifndef SC4_CSC4SIMGRIDUINT16_H
#define SC4_CSC4SIMGRIDUINT16_H
// cSC4SimGridUint16: a grid over the city with a number in each cell (0x44 bytes, 0x0073FE70 allocates it). The class name is from the registration of
// its class table (0x00A87D40, 29 slots; 0x00A87D24 for cIGZSerializable); names of the functions are ours. Slots that nobody has looked at have placeholder names.
#include "gzcom.h"
#include "cIGZSerializable.h"

class cSC4SimGridUint16 : public cIGZUnknown, public cIGZSerializable
{
public:
	cSC4SimGridUint16(uint32_t);   // 0x0045F9B0, does not read its argument
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0045E760
	virtual uint32_t AddRef();   // 0x004664A0
	virtual uint32_t Release();   // 0x0045E120
	virtual bool Init();   // slot 3, 0x0045E110
	virtual bool Shutdown();   // 0x0045FCC0
	virtual uint32_t GetID();   // +0x14, 0x0040CE70
	virtual void SetID(uint32_t id);   // +0x18, 0x0040CE80
	virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void SetCellSizeInTiles(int32_t size);   // +0x24, 0x00465630
	virtual int32_t GetCellSizeInTiles();   // +0x28, 0x0040CF10
	virtual void vfn_0x2c();
	virtual int32_t GetCellCountX();   // +0x30, 0x004ED900
	virtual int32_t GetCellCountZ();   // +0x34, 0x006BDD80
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual uint16_t GetCellValue(int32_t x, int32_t z);   // +0x58, 0x0045FC80
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void SetCellValue(int32_t x, int32_t z, uint16_t value);   // +0x68, 0x0045FCA0
	virtual void vfn_0x6c(); virtual void vfn_0x70();

	virtual bool Write(cIGZOStream &stream);   // 0x0045FBA0
	virtual bool Read(cIGZIStream &stream);   // 0x00465C30
	virtual uint32_t GetGZCLSID();   // 0x00517F70

private:
	char pad_0x08[0x3c];
};
typedef char cSC4SimGridUint16Size[sizeof(cSC4SimGridUint16) == 0x44 ? 1 : -1];

#endif
