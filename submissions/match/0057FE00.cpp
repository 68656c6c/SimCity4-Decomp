class cInterfaceA_0057FE00
{
public:
	virtual void MethodA();

private:
	int refCount;
};

class cInterfaceB_0057FE00
{
public:
	virtual void MethodB();
};

class cInterfaceC_0057FE00
{
public:
	virtual void MethodC();
};

class cInterfaceD_0057FE00
{
public:
	virtual void MethodD();
};

class cBase_0057FE00 : public cInterfaceA_0057FE00, public cInterfaceB_0057FE00, public cInterfaceC_0057FE00
{
public:
	cBase_0057FE00();

private:
	int data[5];
};

class cObject_0057FE00 : public cBase_0057FE00, public cInterfaceD_0057FE00   // 0x28 bytes
{
public:
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
};

#pragma code_seg(".text$0057FE00")
cInterfaceB_0057FE00 *CreateObject_0057FE00()
{
	return new cObject_0057FE00;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterInstanceVolcano/GM1187_0057FE00_M.cpp
// replaces-volatile: operator new of a class with real base classes
