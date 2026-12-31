#ifndef SC4_CIBDDA72DDCELL_H
#define SC4_CIBDDA72DDCELL_H

#include "gzcom.h"

struct cBDDA72DDCellData;
class cIBDDA72DDInner;

// what a child's grid cells (and the playing list entries) implement
// the cell object (constructor 0x009458D6, 0x5C bytes)
class cIBDDA72DDCell : public cIGZUnknown
{
public:
	virtual cIBDDA72DDInner *GetInner() = 0;             // +0x0C
	virtual void SetData(cBDDA72DDCellData *data) = 0;   // +0x10
	virtual void Start() = 0;                            // +0x14
	virtual void Update() = 0;                           // +0x18
	virtual void Stop() = 0;                             // +0x1C
	virtual void Unused08() = 0;
	virtual void SetVolume(uint32_t volume) = 0;         // +0x24
	virtual bool Check() = 0;                            // +0x28
	virtual bool IsPlaying() = 0;                        // +0x2C
	virtual bool IsBlocked() = 0;                        // +0x30
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void SetFlag(bool flag) = 0;                 // +0x3C
	virtual void SetValues(int32_t a, int32_t b, int32_t c) = 0;   // +0x40
	virtual void SetRange(int32_t a, int32_t b) = 0;     // +0x44
	virtual void SetValue48(uint32_t value) = 0;         // +0x48
};

#endif
