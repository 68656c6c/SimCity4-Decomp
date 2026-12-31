#include <hash_map>
#include "gzcom.h"


class cReferencePtr_0056D060
{
public:
	cReferencePtr_0056D060(cIGZUnknown *o) : object(o) { if (object) object->AddRef(); }
	~cReferencePtr_0056D060() { if (object) object->Release(); }

	void Reset()
	{
		cIGZUnknown *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}

	bool operator==(const cReferencePtr_0056D060 &other) const { return object == other.object; }
	cIGZUnknown *Get() const { return object; }

private:
	cIGZUnknown *object;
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
	void Done(cIGZUnknown *key, cIGZUnknown *value);

private:
	char pad_0x00[0xa8c];
	tReferenceMap_0056D060 references;   // +0xa8c
};

#pragma code_seg(".text$0056D060")
void cSC4WatercraftManager_0056D060::Done(cIGZUnknown *key, cIGZUnknown *value)
{
	tReferenceMap_0056D060::iterator it = references.find(cReferencePtr_0056D060(key));
	if (it != references.end() && it->second.reference.Get() == value)
		it->second.reference.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
