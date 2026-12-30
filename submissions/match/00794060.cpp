class cIUnknown_00794060
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00794060
{
	tAutoPtr_00794060() : object(0) {}
	~tAutoPtr_00794060() { if (object) object->Release(); }
	tAutoPtr_00794060 &operator=(cIUnknown_00794060 *other)
	{
		cIUnknown_00794060 *old = object;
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
	cIUnknown_00794060 *object;
};

// reference counting base, 8 bytes
class cRZUnknown_00794060
{
public:
	cRZUnknown_00794060();
	~cRZUnknown_00794060();
	virtual void UnknownMethod();

private:
	int refCount;
};

class cInterfaceA_00794060
{
public:
	virtual void MethodA();
};

class cWindowBase_00794060
{
public:
	cWindowBase_00794060();
	virtual void WindowMethod();

private:
	int data[0x35];
};

extern cIUnknown_00794060 *gService_00794060;   // 0x00B43CC4

class cObject_00794060 : public cWindowBase_00794060, public cRZUnknown_00794060, public cInterfaceA_00794060
{
public:
	cObject_00794060();
	virtual void WindowMethod();
	virtual void UnknownMethod();
	virtual void MethodA();

private:
	int value;            // +0xe4
	tAutoPtr_00794060 service;   // +0xe8
};

#pragma code_seg(".text$00794060")
cObject_00794060::cObject_00794060()
	: value(0)
{
	service = gService_00794060;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1216_00794060_M.cpp
// replaces-volatile: constructor of a class with real base classes and a smart pointer
