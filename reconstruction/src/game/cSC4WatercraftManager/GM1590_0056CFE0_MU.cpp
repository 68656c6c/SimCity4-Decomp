#include <hash_map>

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

	bool operator==(const cReferencePtr_0056CFE0 &other) const { return object == other.object; }
	cIReference_0056CFE0 *Get() const { return object; }

private:
	cIReference_0056CFE0 *object;
};

struct tReferenceHash_0056CFE0
{
	size_t operator()(const cReferencePtr_0056CFE0 &key) const { return reinterpret_cast<size_t>(key.Get()); }
};

typedef std::hash_map<cReferencePtr_0056CFE0, cReferencePtr_0056CFE0, tReferenceHash_0056CFE0> tReferenceMap_0056CFE0;

class cSC4WatercraftManager_0056CFE0
{
public:
	void Done(cIReference_0056CFE0 *key, cIReference_0056CFE0 *value);

private:
	char pad_0x00[0xa8c];
	tReferenceMap_0056CFE0 references;   // +0xa8c
};

#pragma code_seg(".text$0056CFE0")
void cSC4WatercraftManager_0056CFE0::Done(cIReference_0056CFE0 *key, cIReference_0056CFE0 *value)
{
	tReferenceMap_0056CFE0::iterator it = references.find(cReferencePtr_0056CFE0(key));
	if (it != references.end() && it->second.Get() == value)
		it->second.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
