class cInterfaceA_00542F50
{
public:
	virtual void MethodA();
};

// reference counting base, 8 bytes
class cRZUnknown_00542F50
{
public:
	cRZUnknown_00542F50();
	~cRZUnknown_00542F50();
	virtual void UnknownMethod();

private:
	int refCount;
};

class cPartBase_00542F50 : public cInterfaceA_00542F50, public cRZUnknown_00542F50
{
public:
	cPartBase_00542F50() : flag1(false), flag2(false) {}
	virtual void MethodA();
	virtual void UnknownMethod();

private:
	bool flag1;   // +0x0c
	bool flag2;
};

struct tSelection_00542F50
{
	tSelection_00542F50() : first(0), second(0), index(-1) {}
	int first;
	int second;
	int index;
};

class cObject_00542F50 : public cPartBase_00542F50
{
public:
	cObject_00542F50();

private:
	tSelection_00542F50 selection;   // +0x10
};

#pragma code_seg(".text$00542F50")
cObject_00542F50::cObject_00542F50()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/SC4PathInfoView/GM1251_00542F50_M.cpp
// replaces-volatile: constructor of a class with real base classes
