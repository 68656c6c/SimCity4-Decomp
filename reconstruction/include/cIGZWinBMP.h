#ifndef SC4_CIGZWINBMP_H
#define SC4_CIGZWINBMP_H

#include "gzcom.h"

class cIGZBuffer;
class cIGZWin;
struct cRZRect;

// the bitmap window (iid 0xC12CEA13, by 0x009BC06A): 12 slots, vtable 0x00ADF66C. Names and arguments: the functions of cGZWinBMP in work/gx/classtables
class cIGZWinBMP : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // 0x0c
	virtual void SetBMP(cIGZBuffer *buffer) = 0;
	virtual bool GetBMP(uint32_t iid, void **out) const = 0;
	virtual void SetAlphaBlending(bool enable, float alpha) = 0;
	virtual void GetAlphaBlending(bool &enable, float &alpha) const = 0;
	virtual void SetImageArea(cRZRect &area) = 0;   // 0x20
	virtual void GetImageArea(cRZRect &area) const = 0;
	virtual bool GetWinBMPFlag(int32_t flag) const = 0;
	virtual void SetWinBMPFlag(int32_t flag, bool value) = 0;
};

#endif
