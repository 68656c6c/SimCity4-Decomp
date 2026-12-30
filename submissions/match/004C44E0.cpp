class cBase_004C44E0
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	bool QueryInterface(unsigned int interfaceId, void **object);   // 0x009457C6

private:
	int refCount;
};

class cInterfaceA_004C44E0
{
public:
	virtual void MethodA();
};

class cInterfaceB_004C44E0
{
public:
	virtual void MethodB();
};

class cObject_004C44E0 : public cBase_004C44E0, public cInterfaceA_004C44E0, public cInterfaceB_004C44E0
{
public:
	bool QueryInterface(unsigned int interfaceId, void **object);
};

#pragma code_seg(".text$004C44E0")
bool cObject_004C44E0::QueryInterface(unsigned int interfaceId, void **object)
{
	*object = 0;
	if (interfaceId == 0x22e85d8e)
		*object = static_cast<cInterfaceA_004C44E0 *>(this);
	else if (interfaceId == 0x452294aa)
		*object = static_cast<cInterfaceB_004C44E0 *>(this);
	if (*object)
	{
		AddRef();
		return true;
	}
	return cBase_004C44E0::QueryInterface(interfaceId, object);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TutorialUIWinProc/PRM_004C44E0_M.cpp
// replaces-volatile: plain QueryInterface with static_cast
