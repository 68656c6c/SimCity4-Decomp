class cIUnknown_004C5620
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_004C5620
{
	tAutoPtr_004C5620() : object(0) {}
	~tAutoPtr_004C5620() { if (object) object->Release(); }
	tAutoPtr_004C5620 &operator=(cIUnknown_004C5620 *other)
	{
		cIUnknown_004C5620 *old = object;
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
	cIUnknown_004C5620 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_004C5620
{
public:
	cRZUnknown_004C5620();
	~cRZUnknown_004C5620();
	virtual void UnknownMethod();

private:
	int refCount;
};

class cInterfaceA_004C5620
{
public:
	virtual void MethodA();
};

class cInterfaceB_004C5620
{
public:
	virtual void MethodB();
};

class cObject_004C5620 : public cRZUnknown_004C5620, public cInterfaceA_004C5620, public cInterfaceB_004C5620
{
public:
	cObject_004C5620(cIUnknown_004C5620 *owner);
	virtual void UnknownMethod();
	virtual void MethodA();
	virtual void MethodB();

private:
	tAutoPtr_004C5620 owner;   // +0x10
	int value;          // +0x14
};

#pragma code_seg(".text$004C5620")
cObject_004C5620::cObject_004C5620(cIUnknown_004C5620 *newOwner)
	: value(0)
{
	owner = newOwner;
	owner.object->AddRef();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM307_004C5620_M.cpp
// replaces-volatile: constructor of a class with real base classes and a smart pointer
