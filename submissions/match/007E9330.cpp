#include <list>

class cIReference_007E9330
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual unsigned int Release();
};

struct sReference_007E9330
{
	cIReference_007E9330 *object;

	~sReference_007E9330() { if (object) object->Release(); }
};

typedef std::list<sReference_007E9330> tReferenceList_007E9330;

class cOwner_007E9330
{
public:
	tReferenceList_007E9330::iterator Erase(tReferenceList_007E9330::iterator position);

private:
	tReferenceList_007E9330 references;
};

#pragma code_seg(".text$007E9330")
tReferenceList_007E9330::iterator cOwner_007E9330::Erase(tReferenceList_007E9330::iterator position)
{
	return references.erase(position);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_007E9330_M.cpp
// replaces-volatile: std::list erase with a releasing element
