class cIUnknown_00437B20
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00437B20
{
	tAutoPtr_00437B20() : object(0) {}
	~tAutoPtr_00437B20() { if (object) object->Release(); }
	tAutoPtr_00437B20 &operator=(cIUnknown_00437B20 *other)
	{
		cIUnknown_00437B20 *old = object;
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
	cIUnknown_00437B20 *object;
};

class cInputControl_00437B20
{
public:
	~cInputControl_00437B20();   // 0x005FAFC0
	virtual void Method();

private:
	int unknown[9];
};

class cObject_00437B20 : public cInputControl_00437B20
{
public:
	~cObject_00437B20();
	virtual void Method();

private:
	tAutoPtr_00437B20 f28, f2c;
	int unknown30;
	tAutoPtr_00437B20 f34, f38, f3c, f40;
};

#pragma code_seg(".text$00437B20")
cObject_00437B20::~cObject_00437B20()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4MySimInputControlChangeHouse/GM1235_00437B20_M.cpp
// replaces-volatile: destructor with real base class and smart pointer members
