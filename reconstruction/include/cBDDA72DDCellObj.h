#ifndef SC4_CBDDA72DDCELLOBJ_H
#define SC4_CBDDA72DDCELLOBJ_H

#include "cBDDA72DDCellSide.h"
#include "cIBDDA72DDCell.h"

struct cBDDA72DDCellData;
class cFreshPlayer;

class cBDDA72DDCellObj : public cIBDDA72DDCell, public cBDDA72DDCellSide
{
public:
	cBDDA72DDCellObj(cFreshPlayer *owner);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIBDDA72DDInner *GetInner();
	virtual void SetData(cBDDA72DDCellData *data);
	virtual void Start();
	virtual void Update();
	virtual void Stop();
	virtual void Unused08();
	virtual void SetVolume(uint32_t volume);
	virtual bool Check();
	virtual bool IsPlaying();
	virtual bool IsBlocked();
	virtual void Unused13();
	virtual void Unused14();
	virtual void SetFlag(bool flag);                 // +0x3C
	virtual void SetValues(int32_t a, int32_t b, int32_t c);   // +0x40
	virtual void SetRange(int32_t a, int32_t b);     // +0x44
	virtual void SetValue48(uint32_t value);         // +0x48
	uint8_t pad08[0x1C];
	cBDDA72DDCellData *cellData;   // +0x24
	uint8_t pad28[5];
	bool flag2D;            // +0x2D
	uint8_t pad2E[0x2E];
};

#endif
