#include <vector>

struct sResult_006241D0
{
	int a, b, c;
	char d;
};

struct sSource_006241D0
{
	int field_0x00, field_0x04;
	sResult_006241D0 result;   // +0x08
};

class cOwner_006241D0
{
public:
	bool GetFirstResult(sResult_006241D0 &out);

private:
	char pad_0x00[0x10c];
	std::vector<sSource_006241D0> sources;   // +0x10c
};

#pragma code_seg(".text$006241D0")
bool cOwner_006241D0::GetFirstResult(sResult_006241D0 &out)
{
	if (sources.empty())
		return false;
	const sSource_006241D0 &source = sources.front();
	out.a = source.result.a;
	out.b = source.result.b;
	out.c = source.result.c;
	out.d = source.result.d;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_006241D0_M.cpp
// replaces-volatile: std::vector empty() and front()
