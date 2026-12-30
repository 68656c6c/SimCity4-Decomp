#include <vector>

class cIReference_0056CFE0
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
};

class cReferencePtr_0056CFE0
{
public:
	cReferencePtr_0056CFE0(cIReference_0056CFE0 *o) : object(o) { if (object) object->AddRef(); }
	~cReferencePtr_0056CFE0() { if (object) object->Release(); }

	void Reset()
	{
		cIReference_0056CFE0 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}

	cIReference_0056CFE0 *Get() const { return object; }

private:
	cIReference_0056CFE0 *object;
};

struct sNode_0056CFE0
{
	sNode_0056CFE0 *next;
	cReferencePtr_0056CFE0 key;
	cReferencePtr_0056CFE0 value;
};

class cSC4WatercraftManager_0056CFE0
{
public:
	void Done(cIReference_0056CFE0 *key, cIReference_0056CFE0 *value);

private:
	__forceinline sNode_0056CFE0 *Lookup(const cReferencePtr_0056CFE0 &key) const
	{
		sNode_0056CFE0 *node;
		for (node = buckets[reinterpret_cast<unsigned int>(key.Get()) % buckets.size()]; node && node->key.Get() != key.Get(); node = node->next)
			;
		return node;
	}

	char pad_0x00[0xa90];
	std::vector<sNode_0056CFE0 *> buckets;   // +0xa90
};

#pragma code_seg(".text$0056CFE0")
void cSC4WatercraftManager_0056CFE0::Done(cIReference_0056CFE0 *key, cIReference_0056CFE0 *value)
{
	sNode_0056CFE0 *node = Lookup(cReferencePtr_0056CFE0(key));
	if (node && node->value.Get() == value)
		node->value.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WatercraftManager/GM1590_0056CFE0_MU.cpp
// replaces-volatile: bucket vector and a temporary smart pointer key
