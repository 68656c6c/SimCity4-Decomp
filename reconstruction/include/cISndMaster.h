#ifndef SC4_CISNDMASTER_H
#define SC4_CISNDMASTER_H

#include "gzcom.h"

class cISndParams;

class cISndMaster : public cIGZUnknown
{
public:
	virtual void Submit(cISndParams *params) = 0;   // +0x0C
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual bool GetNextMessage(cIGZUnknown **message) = 0;   // +0x48
};

#endif
