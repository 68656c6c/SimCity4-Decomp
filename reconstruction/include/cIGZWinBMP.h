#ifndef SC4_CIGZWINBMP_H
#define SC4_CIGZWINBMP_H

#include "gzcom.h"

class cIGZBuffer;
class cIGZWin;
struct cRZRect;

// the bitmap window (iid 0xC2AFA76F): 12 slots, vtable 0x00ADF66C. Names and arguments: the functions of cGZWinBMP in work/gx/classtables
class cIGZWinBMP : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // 0x0c
	virtual void SetBMP(cIGZBuffer *buffer);
	virtual bool GetBMP(uint32_t iid, void **out) const;
	virtual void SetAlphaBlending(bool enable, float alpha);
	virtual void GetAlphaBlending(bool &enable, float &alpha) const;
	virtual void SetImageArea(cRZRect &area);   // 0x20
	virtual void GetImageArea(cRZRect &area) const;
	virtual bool GetWinBMPFlag(int32_t flag) const;
	virtual void SetWinBMPFlag(int32_t flag, bool value);
};

#endif
