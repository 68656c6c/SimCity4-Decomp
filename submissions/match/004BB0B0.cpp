#include <string>
#include "cRZString.h"


class cIUnknown_004BB0B0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_004BB0B0
{
	tAutoPtr_004BB0B0() : object(0) {}
	~tAutoPtr_004BB0B0() { if (object) object->Release(); }
	tAutoPtr_004BB0B0 &operator=(cIUnknown_004BB0B0 *other)
	{
		cIUnknown_004BB0B0 *old = object;
		if (other != old)
		{
			if (other)
				other->AddRef();
			object = other;
			if (old)
				old->Release();
		}
		return *this;
	}
	cIUnknown_004BB0B0 *object;
};

class cBase_004BB0B0
{
public:
	~cBase_004BB0B0();
	virtual void Method();
};

class cObject_004BB0B0 : public cBase_004BB0B0
{
public:
	~cObject_004BB0B0();
	virtual void Method();
	bool Shutdown();

private:
	bool initialized;       // +0x04
	char pad_0x05[0x6b];
	tAutoPtr_004BB0B0 f70;
	cRZString name;         // +0x74
	int unknown88[2];
	tAutoPtr_004BB0B0 f90, f94, f98, f9c, fa0;
};

#pragma code_seg(".text$004BB0B0")
cObject_004BB0B0::~cObject_004BB0B0()
{
	if (initialized)
		Shutdown();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ViewInputControlEffect/GM1169_004BB0B0_M.cpp
// replaces-volatile: destructor of a class with real members and a base class
