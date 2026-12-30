// flags: o1
class cInterfaceA_00996271
{
public:
	virtual void MethodA();
};

class cInterfaceB_00996271
{
public:
	virtual void MethodB();
};

class cInterfaceC_00996271
{
public:
	virtual void MethodC();
};

class cWinBase_00996271 : public cInterfaceA_00996271, public cInterfaceB_00996271, public cInterfaceC_00996271   // 0x90 bytes
{
public:
	cWinBase_00996271();   // 0x00995CC2
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	int unknown0c[33];
};

class cInterfaceD_00996271
{
public:
	virtual void MethodD();

protected:
	int f94, f98;
};

class cWinManager_00996271 : public cWinBase_00996271, public cInterfaceD_00996271
{
public:
	cWinManager_00996271();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
};

extern cWinManager_00996271 *gWinManager_00996271;   // 0x00BAC004

#pragma code_seg(".text$00996271")
cWinManager_00996271::cWinManager_00996271()
{
	f94 = 0;
	f98 = 0;
	gWinManager_00996271 = this;
}
#pragma code_seg()

class cIUnknown_0099AF6E
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0099AF6E
{
	~tAutoPtr_0099AF6E() { if (object) object->Release(); }
	cIUnknown_0099AF6E *object;
};

class cWinBase_0099AF6E   // 0xd8 bytes
{
public:
	~cWinBase_0099AF6E();   // 0x0099E1A2
	virtual void MethodA();

private:
	int unknown04[53];
};

class cInterfaceB_0099AF6E
{
public:
	virtual void MethodB();

private:
	int unknown04[15];
};

struct tMember_0099AF6E
{
	~tMember_0099AF6E();   // 0x0099A667
	int unknown;
};

class cWindow_0099AF6E : public cWinBase_0099AF6E, public cInterfaceB_0099AF6E
{
public:
	~cWindow_0099AF6E();
	virtual void MethodA();
	virtual void MethodB();
	void Shutdown();   // 0x0099A804

private:
	tAutoPtr_0099AF6E reference;   // +0x118
	tMember_0099AF6E member;       // +0x11c
};

#pragma code_seg(".text$0099AF6E")
cWindow_0099AF6E::~cWindow_0099AF6E()
{
	Shutdown();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/_unsorted/Win99_h.cpp
// replaces-volatile: constructor and destructor with real base classes and members
