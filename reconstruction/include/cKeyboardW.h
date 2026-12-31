#ifndef SC4_CKEYBOARDW_H
#define SC4_CKEYBOARDW_H
// The name is ours.

#include "gzcom.h"

class cKeyboardW
{
public:
	virtual void K0();
	virtual void K1();
	virtual void K2();
	virtual void K3();
	virtual void K4();
	virtual void K5();
	virtual void K6();
	virtual void ProcessKeyDown(uint32_t key);   // slot 7
	virtual void ProcessKeyUp(uint32_t key);   // slot 8
};

#endif
