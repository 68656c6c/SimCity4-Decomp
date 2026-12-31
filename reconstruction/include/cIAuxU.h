#ifndef SC4_CIAUXU_H
#define SC4_CIAUXU_H

#include "gzcom.h"

class cIAuxU : public cIGZUnknown
{
public:
	virtual void u3(); virtual void u4();
	virtual void Sig5();    // +0x14
};

#endif
