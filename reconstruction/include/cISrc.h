#ifndef SC4_CISRC_H
#define SC4_CISRC_H

#include "gzcom.h"

class cISrc : public cIGZUnknown
{
public:
	virtual void u3(); virtual void u4();
	virtual void Sig5();    // +0x14
	virtual void u6(); virtual void u7(); virtual void u8(); virtual void u9(); virtual void u10();
	virtual void u11(); virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
	virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19(); virtual void u20();
	virtual void u21(); virtual void u22(); virtual void u23(); virtual void u24(); virtual void u25();
	virtual void u26();
	virtual bool Read(void *dst, uint32_t n);   // +0x6C
	virtual void u28(); virtual void u29(); virtual void u30(); virtual void u31(); virtual void u32();
	virtual void u33(); virtual void u34(); virtual void u35(); virtual void u36(); virtual void u37();
	virtual void u38(); virtual void u39(); virtual void u40(); virtual void u41(); virtual void u42();
	virtual void u43(); virtual void u44(); virtual void u45(); virtual void u46(); virtual void u47();
	virtual void u48(); virtual void u49(); virtual void u50(); virtual void u51();
	virtual uint32_t GetSize();   // +0xD0
};

#endif
