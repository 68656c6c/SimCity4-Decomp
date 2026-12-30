#include <vector>

struct sResourceKey_004E1E10
{
	unsigned int type, group, instance;

	sResourceKey_004E1E10(unsigned int t, unsigned int g, unsigned int i) : type(t), group(g), instance(i) {}
};

bool FindSoundBank_004E1E10(int a, int b, unsigned int &instance);   // 0x005FD480

class cBase_004E1E10
{
public:
	virtual void vfn_0x00();
};

class cISoundBankLoader_004E1E10
{
public:
	virtual void LoadSoundBank(int a, int b);
};

class cSC4AudioAEMSEventSystem_004E1E10 : public cBase_004E1E10, public cISoundBankLoader_004E1E10
{
public:
	virtual void LoadSoundBank(int a, int b);
	void StopAll();
	bool Load(const sResourceKey_004E1E10 &key);

private:
	void ClearHandles()
	{
		for (unsigned int i = 0; i < handles.size(); ++i)
			handles[i] = 0;
	}

	char pad_0x08[0x20];
	std::vector<int> handles;   // +0x28
};

#pragma code_seg(".text$004E1E10")
void cSC4AudioAEMSEventSystem_004E1E10::LoadSoundBank(int a, int b)
{
	unsigned int instance = 0xebf44df7;
	FindSoundBank_004E1E10(a, b, instance);
	cSC4AudioAEMSEventSystem_004E1E10 *system = this;
	system->StopAll();
	system->ClearHandles();
	system->Load(sResourceKey_004E1E10(0, 0x8a5971c5, instance));
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4AudioAEMSEventSystem/PRM_004E1E10_MU.cpp
// replaces-volatile: std::vector size() and operator[]
