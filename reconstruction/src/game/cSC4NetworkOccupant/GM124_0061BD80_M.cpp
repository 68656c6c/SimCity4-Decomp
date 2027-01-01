#include "cSC4NetworkOccupant.h"

// TODO(types): a std::set<int>, filled by StaticInit() (0x0061C690); with the real type the comparison comes out differently.
struct tIntersectionSet_0061BD80
{
	void *head;
	void **Find(void **node, const int *pieceID);   // 0x00497520
};
extern tIntersectionSet_0061BD80 DAT_00b4528c;

#pragma code_seg(".text$0061BD80")
bool cSC4NetworkOccupant::IsIntersection() const
{
	if (!HasNetworkFlag(0x40))
		return false;
	int pieceID = PieceId();
	void *node;
	return *DAT_00b4528c.Find(&node, &pieceID) != DAT_00b4528c.head;
}
#pragma code_seg()
