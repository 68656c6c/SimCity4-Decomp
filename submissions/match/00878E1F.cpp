// flags: o1
class __declspec(novtable) cInterfaceA_00878E1F
{
public:
	virtual void MethodA();
};

class cInterfaceB_00878E1F
{
public:
	virtual void MethodB();
};

class __declspec(novtable) cBase_00878E1F : public cInterfaceA_00878E1F, public cInterfaceB_00878E1F
{
public:
	cBase_00878E1F() : f08(0), f0c(1.0f), f10(0) {}
	virtual void MethodA();
	virtual void MethodB();

private:
	int f08;
	float f0c;
	int f10;
};

class cObject_00878E1F : public cBase_00878E1F
{
public:
	cObject_00878E1F();
	virtual void MethodA();
	virtual void MethodB();
};

#pragma code_seg(".text$00878E1F")
cObject_00878E1F::cObject_00878E1F()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/_unsorted/D38_SvRel.cpp
// replaces-volatile: constructor with a base class that has its own initialisers
