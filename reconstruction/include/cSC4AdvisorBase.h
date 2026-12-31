#ifndef SC4_CSC4ADVISORBASE_H
#define SC4_CSC4ADVISORBASE_H
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC): the base of the advisors.
#include "cSC4Advisor.h"

class cSC4AdvisorBase : public cSC4Advisor
{
public:
	cSC4AdvisorBase();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase();              // 0x0040FCC0

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual void simulate_day();
	virtual void simulate_month();
	virtual void update_variables();

	void post_self_update(uint32_t a, uint32_t b);   // 0x0040D910

protected:
	bool mB8;                                 // +0xB8
	bool mB9;                                 // +0xB9
	int32_t mBC;                              // +0xBC
};

#endif
