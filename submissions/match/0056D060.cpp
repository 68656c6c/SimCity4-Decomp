#include <vector>

class cIReference_0056D060
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
};

class cReferencePtr_0056D060
{
public:
	cReferencePtr_0056D060(cIReference_0056D060 *o) : object(o) { if (object) object->AddRef(); }
	~cReferencePtr_0056D060() { if (object) object->Release(); }

	void Reset()
	{
		cIReference_0056D060 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}

	cIReference_0056D060 *Get() const { return object; }

private:
	cIReference_0056D060 *object;
};

struct sNode_0056D060
{
	sNode_0056D060 *next;
	cReferencePtr_0056D060 key;
	int field_0x08;
	cReferencePtr_0056D060 value;   // +0x0c
};

class cSC4WatercraftManager_0056D060
{
public:
	void Done(cIReference_0056D060 *key, cIReference_0056D060 *value);

private:
	__forceinline sNode_0056D060 *Lookup(const cReferencePtr_0056D060 &key) const
	{
		sNode_0056D060 *node;
		for (node = buckets[reinterpret_cast<unsigned int>(key.Get()) % buckets.size()]; node && node->key.Get() != key.Get(); node = node->next)
			;
		return node;
	}

	char pad_0x00[0xa90];
	std::vector<sNode_0056D060 *> buckets;   // +0xa90
};

#pragma code_seg(".text$0056D060")
void cSC4WatercraftManager_0056D060::Done(cIReference_0056D060 *key, cIReference_0056D060 *value)
{
	sNode_0056D060 *node = Lookup(cReferencePtr_0056D060(key));
	if (node && node->value.Get() == value)
		node->value.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WatercraftManager/GM1571_0056D060_MU.cpp
// replaces-volatile: bucket vector and a temporary smart pointer key
