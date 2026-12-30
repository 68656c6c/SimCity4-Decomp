class cIUnknown_00438770
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00438770
{
	tAutoPtr_00438770() : object(0) {}
	~tAutoPtr_00438770() { if (object) object->Release(); }
	tAutoPtr_00438770 &operator=(cIUnknown_00438770 *other)
	{
		cIUnknown_00438770 *old = object;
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
	cIUnknown_00438770 *object;
};

class cInputControl_00438770
{
public:
	~cInputControl_00438770();   // 0x005FAFC0
	virtual void Method();

private:
	int unknown[9];
};

class cObject_00438770 : public cInputControl_00438770
{
public:
	~cObject_00438770();
	virtual void Method();

private:
	tAutoPtr_00438770 f28, f2c;
	int unknown30;
	tAutoPtr_00438770 f34, f38, f3c, f40;
};

#pragma code_seg(".text$00438770")
cObject_00438770::~cObject_00438770()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4MySimInputControlChangeHouse/GM1236_00438770_M.cpp
// replaces-volatile: destructor with real base class and smart pointer members
