#ifndef SC4_CCRITSECW_H
#define SC4_CCRITSECW_H
// The name is ours.

// (a critical section as the window manager holds it: vptr, slots 1 and 2 enter and leave)
class cCritSecW
{
public:
	virtual void S0();
	virtual void Enter();
	virtual void Leave();
};

#endif
