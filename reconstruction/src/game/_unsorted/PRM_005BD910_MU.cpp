#include <vector>

class cIEffect_005BD910
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
	virtual void vfn_0x0c();
	virtual void Stop(int immediate);   // +0x10
	virtual bool IsActive();            // +0x14
};

class cISound_005BD910
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
	virtual void vfn_0x0c();
	virtual void Stop(int immediate);   // +0x10
};

struct sSoundPtr_005BD910
{
	cISound_005BD910 *object;

	void Reset()
	{
		cISound_005BD910 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}
};

struct cEffectPtr_005BD910
{
	~cEffectPtr_005BD910() { if (object) object->Release(); }
	cEffectPtr_005BD910 &operator=(const cEffectPtr_005BD910 &other)
	{
		cIEffect_005BD910 *old = object;
		object = other.object;
		if (object)
			object->AddRef();
		if (old)
			old->Release();
		return *this;
	}
	cIEffect_005BD910 *operator->() const { return object; }

	cIEffect_005BD910 *object;
};

class cOwner_005BD910
{
public:
	void Stop(int immediate);

private:
	char pad_0x00[0x10];
	bool running;               // +0x10
	char pad_0x11[0x87];
	sSoundPtr_005BD910 sound;          // +0x98
	std::vector<cEffectPtr_005BD910> effects;   // +0x9c
};

#pragma code_seg(".text$005BD910")
void cOwner_005BD910::Stop(int immediate)
{
	if (sound.object)
	{
		sound.object->Stop(immediate);
		sound.Reset();
	}
	if (immediate)
	{
		if (!effects.empty())
		{
			for (unsigned int i = 0; i < effects.size(); ++i)
			{
				if (effects[i]->IsActive())
					effects[i]->Stop(immediate);
			}
			effects.clear();
		}
	}
	running = false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
