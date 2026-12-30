class cTimer_004E4F60   // 0x28 bytes
{
public:
	cTimer_004E4F60(float value);   // 0x004F12E0
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	void Start();        // 0x00648F00

private:
	int unknown04[9];
};

struct tTimerPtr_004E4F60
{
	tTimerPtr_004E4F60 &operator=(cTimer_004E4F60 *other)
	{
		cTimer_004E4F60 *old = object;
		if (other != old)
		{
			if (other)
				other->AddRef();
			object = other;
			if (old)
				old->Release();
		}
		return *this;
	}
	tTimerPtr_004E4F60 &operator=(const tTimerPtr_004E4F60 &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}
	cTimer_004E4F60 *operator->() const { return object; }
	cTimer_004E4F60 *object;
};

void *operator new(unsigned int size);   // 0x005E55E0

class cTimerOwner_004E4F60
{
public:
	void CreateTimers();

private:
	char pad_0x00[0x20];
	float value1, value2;          // +0x20
	tTimerPtr_004E4F60 first;            // +0x28
	tTimerPtr_004E4F60 second;           // +0x2c
	tTimerPtr_004E4F60 third;            // +0x30
	int mode;                      // +0x34
};

#pragma code_seg(".text$004E4F60")
void cTimerOwner_004E4F60::CreateTimers()
{
	first = new cTimer_004E4F60(value1);
	first->Start();
	if (mode != 1)
	{
		second = new cTimer_004E4F60(value2);
		second->Start();
		float value;
		if (mode == 2)
			value = value2;
		else
			value = value1;
		third = new cTimer_004E4F60(value);
		third->Start();
	}
	else
		second = first;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4AudioAmbienceLayer/GM1668_004E4F60_MU.cpp
// replaces-volatile: new with float arguments and a smart pointer
