#include <hash_map>
#include "gzcom.h"


class cReferencePtr_0056CFE0
{
public:
	cReferencePtr_0056CFE0(cIGZUnknown *o) : object(o) { if (object) object->AddRef(); }
	~cReferencePtr_0056CFE0() { if (object) object->Release(); }

	void Reset()
	{
		cIGZUnknown *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}

	bool operator==(const cReferencePtr_0056CFE0 &other) const { return object == other.object; }
	cIGZUnknown *Get() const { return object; }

private:
	cIGZUnknown *object;
};

struct tReferenceHash_0056CFE0
{
	size_t operator()(const cReferencePtr_0056CFE0 &key) const { return reinterpret_cast<size_t>(key.Get()); }
};

typedef std::hash_map<cReferencePtr_0056CFE0, cReferencePtr_0056CFE0, tReferenceHash_0056CFE0> tReferenceMap_0056CFE0;

class cSC4WatercraftManager_0056CFE0
{
public:
	void Done(cIGZUnknown *key, cIGZUnknown *value);

private:
	char pad_0x00[0xa8c];
	tReferenceMap_0056CFE0 references;   // +0xa8c
};

#pragma code_seg(".text$0056CFE0")
void cSC4WatercraftManager_0056CFE0::Done(cIGZUnknown *key, cIGZUnknown *value)
{
	tReferenceMap_0056CFE0::iterator it = references.find(cReferencePtr_0056CFE0(key));
	if (it != references.end() && it->second.Get() == value)
		it->second.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
