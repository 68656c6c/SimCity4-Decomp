#include <list>
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4LotDeveloper.h"

extern cISC4LotManager *DAT_00b43d08_006C77D0;
struct CursorList_006C77D0 { void *head; void remove(cLotCursor *const &cursor); };
struct LotNode_006C77D0 { LotNode_006C77D0 *next, *prev; cISC4Lot *lot; };
struct LotOwner_006C77D0 { LotNode_006C77D0 *head; CursorList_006C77D0 cursors; };
// Position in the list of lots, which knows its cursors
struct cLotCursor
{
	LotNode_006C77D0 *current;
	LotOwner_006C77D0 *owner;
	bool HasMore() const { return owner && current != owner->head; }
	cISC4Lot *Next() { LotNode_006C77D0 *node = current; current = node->next; return node->lot; }
	~cLotCursor() { if (owner) owner->cursors.remove(this); }
};

#pragma code_seg(".text$006C77D0")
void cSC4LotDeveloper::SetForceEmptyLotBaseTextures(bool force)
{
	if (force != mForceEmptyLotBaseTextures)
	{
		mForceEmptyLotBaseTextures = force;
		cLotCursor *cursor = static_cast<cLotCursor *>(DAT_00b43d08_006C77D0->GetSafeLotIterator());
		while (cursor->HasMore())
		{
			cISC4Lot *lot = cursor->Next();
			if (mForceEmptyLotBaseTextures)
				SetEmptyLotBaseTexture(lot);
			else
				SetNormalLotBaseTexture(lot, lot->GetLotConfiguration(), true);
		}
		delete cursor;
	}
}
#pragma code_seg()
