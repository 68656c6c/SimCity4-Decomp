#include <algorithm>
#include <list>

class cIUnknown_00578310
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

typedef std::list<cIUnknown_00578310 *> tObjectList_00578310;

class cObject_00578310
{
public:
	bool Notify(cIUnknown_00578310 *object);

private:
	int unknown[3];
	tObjectList_00578310 objects;             // +0x0c
	bool inserting;                    // +0x10
	char pad_0x11[7];
	tObjectList_00578310::iterator position;  // +0x18
};

#pragma code_seg(".text$00578310")
bool cObject_00578310::Notify(cIUnknown_00578310 *object)
{
	if (inserting)
	{
		objects.insert(position, object);
		return true;
	}

	tObjectList_00578310::iterator i = std::find(objects.begin(), objects.end(), object);
	if (i == objects.end())
		return false;
	objects.erase(i);
	object->Release();
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterManagerVolcano/MB_00578310_MKUU.cpp
// replaces-volatile: std::list with std::find and erase
