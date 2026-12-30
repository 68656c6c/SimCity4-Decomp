#include <hash_map>

struct tValue_00713750
{
	int field_0x00;
	float value;
};

typedef std::hash_map<unsigned int, tValue_00713750> tValueMap_00713750;

class cSC4TrafficSimulator_00713750
{
public:
	bool ScaleValues(int unused);

private:
	char pad_0x00[0x70c];
	tValueMap_00713750 values;   // +0x70c
	char pad_0x720[0x25c];
	float scale;           // +0x97c
};

#pragma code_seg(".text$00713750")
bool cSC4TrafficSimulator_00713750::ScaleValues(int)
{
	tValueMap_00713750::iterator it;
	for (it = values.begin(); it != values.end(); ++it)
		it->second.value = scale * it->second.value;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
