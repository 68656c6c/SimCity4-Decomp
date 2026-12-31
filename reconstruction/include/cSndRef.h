#ifndef SC4_CSNDREF_H
#define SC4_CSNDREF_H
// cRefA, cRefB, from src/o1/cSndSystem/SndSystem.cpp; the names are ours

#include "gzcom.h"

// Smart pointers with an out-of-line constructor that adds a reference: A has
// it at 0x0096E773, B at 0x004F20C0 (identical code in two modules).
// smart pointers whose constructor is out of line (see SndSystem.cpp)
// the element of the two lists
template <class T> class cRefA
{
public:
	cRefA() : p(0) {}
	cRefA(T *q);   // 0x0096E773
	cRefA(const cRefA &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cRefA()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

template <class T> class cRefB
{
public:
	cRefB() : p(0) {}
	cRefB(T *q);   // 0x004F20C0
	cRefB(const cRefB &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	~cRefB()
	{
		if (p)
			p->Release();
	}
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};

#endif
