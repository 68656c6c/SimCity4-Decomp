#include <vector>

class cIPropRequester_006F1080
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
};

class cOwner_006F1080
{
public:
	void RemovePropRequester(cIPropRequester_006F1080 *requester);

private:
	char pad_0x00[0xa04];
	std::vector<cIPropRequester_006F1080 *> requesters;   // +0xa04
};

#pragma code_seg(".text$006F1080")
void cOwner_006F1080::RemovePropRequester(cIPropRequester_006F1080 *requester)
{
	for (std::vector<cIPropRequester_006F1080 *>::iterator it = requesters.begin(); it != requesters.end(); ++it)
	{
		if (*it == requester)
		{
			requesters.erase(it);
			requester->Release();
			break;
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_006F1080_M.cpp
// replaces-volatile: std::vector erase
