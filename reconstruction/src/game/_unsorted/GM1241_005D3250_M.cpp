#include <map>
#include <set>

class cIReference_005D3250
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
};

struct sReference_005D3250
{
	cIReference_005D3250 *object;

	void Reset()
	{
		cIReference_005D3250 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}
};

struct tValue_005D3250
{
	int field_0x00, field_0x04;
	std::set<int> ids;
};

typedef std::map<int, tValue_005D3250> tValueMap_005D3250;

class cOwner_005D3250
{
public:
	void Reset();

private:
	char pad_0x00[0xc];
	bool field_0x0c;
	tValueMap_005D3250 first;      // +0x10
	tValueMap_005D3250 second;     // +0x1c
	int field_0x28, field_0x2c;
	bool field_0x30, field_0x31;
	sReference_005D3250 reference;   // +0x34
};

#pragma code_seg(".text$005D3250")
void cOwner_005D3250::Reset()
{
	field_0x0c = false;
	first.clear();
	second.clear();
	field_0x28 = 0;
	field_0x2c = 0;
	field_0x30 = false;
	field_0x31 = false;
	reference.Reset();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
