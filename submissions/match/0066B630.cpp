#include <vector>

class cInterfaceA_0066B630
{
public:
	virtual void MethodA();
};

class cInterfaceB_0066B630
{
public:
	virtual void MethodB();
};

class cWindowPart_0066B630
{
public:
	virtual void WindowMethod();

private:
	int data[0x35];
};

class cWindow_0066B630 : public cWindowPart_0066B630, public cInterfaceA_0066B630
{
public:
	cWindow_0066B630();

private:
	int data[9];
};

class cObject_0066B630 : public cWindow_0066B630, public cInterfaceB_0066B630
{
public:
	cObject_0066B630();
	virtual void WindowMethod();
	virtual void MethodA();
	virtual void MethodB();

private:
	std::vector<int> items;   // +0x104
};

#pragma code_seg(".text$0066B630")
cObject_0066B630::cObject_0066B630()
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1251_0066B630_M.cpp
// replaces-volatile: constructor of a class with real base classes and a std::vector
