#include <list>

class cItem_00579BA0
{
public:
	virtual bool QueryInterface(unsigned int id, void **out);

	bool As(unsigned int id, void **out)
	{
		*out = 0;
		return QueryInterface(id, out);
	}
};

class cItemHolder_00579BA0
{
public:
	virtual void vfn_0x00();

protected:
	std::list<cItem_00579BA0 *> items;
	int fields[3];
};

class cIFireSource_00579BA0
{
public:
	virtual void *GetFireInstance();
};

// GetFireInstance is called through the second base, 0x10 behind the list.
class cOwner_00579BA0 : public cItemHolder_00579BA0, public cIFireSource_00579BA0
{
public:
	virtual void *GetFireInstance();
};

#pragma code_seg(".text$00579BA0")
void *cOwner_00579BA0::GetFireInstance()
{
	if (items.empty())
		return 0;
	void *instance;
	items.front()->As(0x49b43f58, &instance);
	return instance;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM99_00579BA0_M.cpp
// replaces-volatile: std::list empty() and front()
