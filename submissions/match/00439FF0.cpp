class cIUnknown_00439FF0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00439FF0
{
	tAutoPtr_00439FF0() : object(0) {}
	~tAutoPtr_00439FF0() { if (object) object->Release(); }
	tAutoPtr_00439FF0 &operator=(cIUnknown_00439FF0 *other)
	{
		cIUnknown_00439FF0 *old = object;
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
	cIUnknown_00439FF0 *object;
};

class cInputControl_00439FF0
{
public:
	~cInputControl_00439FF0();   // 0x005FAFC0
	virtual void Method();

private:
	int unknown[9];
};

class cObject_00439FF0 : public cInputControl_00439FF0
{
public:
	~cObject_00439FF0();
	virtual void Method();

private:
	tAutoPtr_00439FF0 f28, f2c;
	int unknown30;
	tAutoPtr_00439FF0 f34, f38, f3c, f40;
};

#pragma code_seg(".text$00439FF0")
cObject_00439FF0::~cObject_00439FF0()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1236_00439FF0_M.cpp
// replaces-volatile: destructor with real base class and smart pointer members
