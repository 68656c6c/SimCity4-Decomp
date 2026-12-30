#include <list>

class cIDeal_006CF660
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int GetType();   // +0x14
};

class cDealPtr_006CF660
{
public:
	cDealPtr_006CF660(const cDealPtr_006CF660 &other) : object(other.object) { if (object) object->AddRef(); }
	~cDealPtr_006CF660() { object->Release(); }
	cIDeal_006CF660 *operator->() const { return object; }

private:
	cIDeal_006CF660 *object;
};

struct sHasType_006CF660
{
	int type;

	bool operator()(cDealPtr_006CF660 deal) const { return deal->GetType() == type; }
};

typedef std::list<cDealPtr_006CF660>::iterator tDealIterator_006CF660;

#pragma code_seg(".text$006CF660")
// std::find_if over a list of smart pointers; the predicate takes its argument by value.
tDealIterator_006CF660 FindDeal_006CF660(tDealIterator_006CF660 first, tDealIterator_006CF660 last, sHasType_006CF660 predicate)
{
	while (first != last && !predicate(*first))
		++first;
	return first;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4NeighborDeal/PRM_006CF660_M.cpp
// replaces-volatile: find_if with a smart pointer taken by value
