#include <hash_map>

extern int kEmptyValue_00711460;   // 0x00AB31D0

typedef std::hash_map<unsigned int, int> tValueMap_00711460;

class cSC4TrafficSimulator_00711460
{
public:
	int *GetTrafficEdgeDensity(unsigned char a, unsigned char b, unsigned char c, char d);

private:
	char pad_0x00[0x178];
	tValueMap_00711460 values;   // +0x178
};

#pragma code_seg(".text$00711460")
int *cSC4TrafficSimulator_00711460::GetTrafficEdgeDensity(unsigned char a, unsigned char b, unsigned char c, char d)
{
	bool flag = d != 0;
	unsigned int key = (((((unsigned int)flag << 8) | c) << 8) | a) << 8 | b;
	tValueMap_00711460::iterator it = values.find(key);
	if (it == values.end())
		return &kEmptyValue_00711460;
	return &it->second;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
