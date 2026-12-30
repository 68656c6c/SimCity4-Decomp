class cInterfaceA_005C22F0
{
public:
	virtual void MethodA();
};

class cInterfaceB_005C22F0
{
public:
	virtual void MethodB();
};

class cInterfaceC_005C22F0
{
public:
	virtual void MethodC();
};

class cBase_005C22F0 : public cInterfaceA_005C22F0, public cInterfaceB_005C22F0
{
public:
	cBase_005C22F0(unsigned classID, int unused);   // 0x0091DE0F

private:
	int data[5];
};

class cObject_005C22F0 : public cBase_005C22F0, public cInterfaceC_005C22F0
{
public:
	cObject_005C22F0();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	int value;   // +0x20
};

#pragma code_seg(".text$005C22F0")
cObject_005C22F0::cObject_005C22F0()
	: cBase_005C22F0(0x1CAB77D3, 0), value(0)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1252_005C22F0_M.cpp
// replaces-volatile: constructor of a class with real base classes
