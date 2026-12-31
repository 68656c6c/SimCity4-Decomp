#ifndef SC4_CRZTHREADOBJ_H
#define SC4_CRZTHREADOBJ_H

#include "gzcom.h"

class cRZThreadObj
{
public:
	cRZThreadObj();
	virtual ~cRZThreadObj();
	virtual void SetRunnable(void *runnable);
	virtual int Create(void *function, void *argument);
	virtual uint32_t Slot3();
	virtual void Wait();
	virtual void Start();
	virtual void Slot6();
	virtual void Signal();
	virtual void Join(int timeout);
	virtual uint32_t GetPriority();
	virtual uint32_t SetPriority(int32_t priority);
	virtual int IsRunning();
	virtual void Slot12();
	virtual uint32_t Slot13();
	virtual void Slot14();
	virtual void GetThreadId(uint32_t *out);
	virtual void Slot16();
private:
	void *data;
};

#endif
