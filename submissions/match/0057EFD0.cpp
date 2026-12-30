#include <list>

class cIUnknown_0057EFD0
{
public:
	virtual bool QueryInterface(unsigned int id, void **out);
};

class cDisasterInstance_0057EFD0
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();

	cDisasterInstance_0057EFD0();   // 0x0057EF20
	void Init();             // 0x0057ED10

private:
	char pad_0x04[0x3c];
};

class cSC4DisasterManagerToxic_0057EFD0
{
public:
	void *GetInstance();

private:
	int fields[5];
	std::list<cIUnknown_0057EFD0 *> instances;   // +0x14
};

#pragma code_seg(".text$0057EFD0")
void *cSC4DisasterManagerToxic_0057EFD0::GetInstance()
{
	if (instances.empty())
	{
		cDisasterInstance_0057EFD0 *created = new cDisasterInstance_0057EFD0;
		created->Init();
		created->AddRef();
		return created;
	}
	cIUnknown_0057EFD0 *first = instances.front();
	void *instance = 0;
	first->QueryInterface(0xebfb0403, &instance);
	return instance;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterManagerToxic/GM1331_0057EFD0_MU.cpp
// replaces-volatile: std::list empty() and front()
