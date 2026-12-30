#include <hash_map>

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

	bool operator==(const cReferencePtr_0056D060 &other) const { return object == other.object; }
	cIReference_0056D060 *Get() const { return object; }

private:
	cIReference_0056D060 *object;
};

struct tReferenceHash_0056D060
{
	size_t operator()(const cReferencePtr_0056D060 &key) const { return reinterpret_cast<size_t>(key.Get()); }
};

struct tEntry_0056D060
{
	int field_0x00;
	cReferencePtr_0056D060 reference;
};

typedef std::hash_map<cReferencePtr_0056D060, tEntry_0056D060, tReferenceHash_0056D060> tReferenceMap_0056D060;

class cSC4WatercraftManager_0056D060
{
public:
	void Done(cIReference_0056D060 *key, cIReference_0056D060 *value);

private:
	char pad_0x00[0xa8c];
	tReferenceMap_0056D060 references;   // +0xa8c
};

#pragma code_seg(".text$0056D060")
void cSC4WatercraftManager_0056D060::Done(cIReference_0056D060 *key, cIReference_0056D060 *value)
{
	tReferenceMap_0056D060::iterator it = references.find(cReferencePtr_0056D060(key));
	if (it != references.end() && it->second.reference.Get() == value)
		it->second.reference.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
