#include <vector>

class cIUnknown_00471290
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_00471290
{
	tAutoPtr_00471290() : object(0) {}
	~tAutoPtr_00471290() { if (object) object->Release(); }
	tAutoPtr_00471290 &operator=(cIUnknown_00471290 *other)
	{
		cIUnknown_00471290 *old = object;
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
	cIUnknown_00471290 *object;
};

class __declspec(novtable) cInterfaceA_00471290
{
public:
	virtual void MethodA();
};

class __declspec(novtable) cInterfaceB_00471290
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cInterfaceC_00471290
{
public:
	virtual void MethodC();
};

class __declspec(novtable) cInterfaceD_00471290
{
public:
	virtual void MethodD();
};

class __declspec(novtable) cInterfaceE_00471290
{
public:
	virtual void MethodE();
};

struct tBase1_00471290 : public cInterfaceB_00471290, public cInterfaceC_00471290, public cInterfaceD_00471290 { int data[4]; };
struct tBase_00471290 : public tBase1_00471290, public cInterfaceE_00471290
{
	~tBase_00471290();   // 0x005E8C40
	int data[12];
};

class cObject_00471290 : public cInterfaceA_00471290, public tBase_00471290
{
public:
	~cObject_00471290();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();

private:
	tAutoPtr_00471290 reference;     // +0x54
	std::vector<int> items;   // +0x58
};

#pragma code_seg(".text$00471290")
cObject_00471290::~cObject_00471290()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1241_00471290_M.cpp
// replaces-volatile: destructor with real base classes and members
