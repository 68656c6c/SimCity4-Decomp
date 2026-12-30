#include <list>
#include <algorithm>

class cIReference_00565FA0
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
};

class cSC4ViewInputControlPlayerDrive_00565FA0
{
public:
	void Add(cIReference_00565FA0 *object);

private:
	char pad_0x00[0x64];
	std::list<cIReference_00565FA0 *> objects;   // +0x64
};

#pragma code_seg(".text$00565FA0")
void cSC4ViewInputControlPlayerDrive_00565FA0::Add(cIReference_00565FA0 *object)
{
	if (object)
	{
		std::list<cIReference_00565FA0 *>::iterator it = std::find(objects.begin(), objects.end(), object);
		if (it == objects.end())
		{
			object->AddRef();
			objects.push_back(object);
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ViewInputControlPlayerDrive/GM90_00565FA0_M.cpp
// replaces-volatile: std::find and std::list push_back
