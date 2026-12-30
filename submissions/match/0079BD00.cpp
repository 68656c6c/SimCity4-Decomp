#include <vector>

class cInterfaceA_0079BD00
{
public:
	virtual void MethodA();
};

class cInterfaceB_0079BD00
{
public:
	virtual void MethodB();
};

class cWindowPart_0079BD00
{
public:
	virtual void WindowMethod();

private:
	int data[0x35];
};

class cWindow_0079BD00 : public cWindowPart_0079BD00, public cInterfaceA_0079BD00
{
public:
	cWindow_0079BD00(int parameter);

private:
	int data[12];
};

struct tHistoryEntry_0079BD00   // 0x14 bytes
{
	int data[5];
};

extern std::vector<tHistoryEntry_0079BD00> gHistory_0079BD00;   // 0x00B4DFDC

class cObject_0079BD00 : public cWindow_0079BD00, public cInterfaceB_0079BD00
{
public:
	cObject_0079BD00();
	virtual void WindowMethod();
	virtual void MethodA();
	virtual void MethodB();

private:
	int unknown110;
	int unknown114;
	int unknown118;
	int historyPosition;   // +0x11c
};

#pragma code_seg(".text$0079BD00")
cObject_0079BD00::cObject_0079BD00()
	: cWindow_0079BD00(0), unknown110(0)
{
	historyPosition = gHistory_0079BD00.size();
	unknown114 = 0;
	unknown118 = 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4CheatCodeEntryDialog/GM378_0079BD00_M.cpp
// replaces-volatile: constructor of a class with real base classes
