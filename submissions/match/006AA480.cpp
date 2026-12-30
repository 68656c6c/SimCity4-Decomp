#include <map>

class cIUnknown_006AA480
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_006AA480
{
	void Reset()
	{
		cIUnknown_006AA480 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}
	cIUnknown_006AA480 *object;
};

class cEffect_006AA480 : public cIUnknown_006AA480
{
public:
	void Stop()
	{
		if (active)
		{
			active = false;
			source.Reset();
		}
	}

private:
	int unknown;
	bool active;                  // +0x08
	char pad_0x09[0x57];
	tAutoPtr_006AA480 source;     // +0x60
};

class cEffectManager_006AA480
{
public:
	void Remove(unsigned long id);

private:
	typedef std::map<unsigned long, cEffect_006AA480 *> tEffectMap;
	char pad_0x00[0x4c];
	tEffectMap effects;     // +0x4c
};

#pragma code_seg(".text$006AA480")
void cEffectManager_006AA480::Remove(unsigned long id)
{
	tEffectMap::iterator i = effects.find(id);
	if (i != effects.end())
	{
		cEffect_006AA480 *effect = i->second;
		if (effect)
		{
			effect->Stop();
			effect->Release();
		}
		effects.erase(i);
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_006AA480_MU.cpp
// replaces-volatile: std::map find and erase, smart pointer Reset
