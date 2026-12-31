#include "cISC4BudgetSimulator.h"
#include "cISC4LineItem.h"
#include "cISC4Occupant.h"
#include "SC4Percentage.h"
struct Sa_6D52_006D5200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb_6D52_006D5200 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_6D52_006D5200 { Sb_6D52_006D5200 *p; void F_00411870_006D5200(); };
Sa_6D52_006D5200 *__cdecl GetSrv_8793EC_6D52_006D5200();
extern Sb_6D52_006D5200 *g_B207E4_6D52_006D5200;
#define GETA_6D52_006D5200(G) if (!G) { Hold_6D52_006D5200 hd; hd.p = 0; Sa_6D52_006D5200 *s = GetSrv_8793EC_6D52_006D5200(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p); G = hd.p; hd.F_00411870_006D5200(); }
struct Nd_6D52_006D5200 { Nd_6D52_006D5200 *next, *prev; cISC4Occupant *val; };
// std::list<cISC4Occupant *> with the pool allocator (see the sibling 006D5630), cut down to the one method used here.
struct OccupantList_006D5200 { Nd_6D52_006D5200 *h; void remove(cISC4Occupant * const &v); };

class cSC4ParkManager
{
public:
	char pad_0x00[0x18];
	OccupantList_006D5200 parks;       // 0x18, occupant group 0x1006
	OccupantList_006D5200 group1702;   // 0x1c, occupant group 0x1702
	int pad_0x20;
	cISC4BudgetSimulator *budgetSimulator;   // 0x24

	void RemoveOccupant(cISC4Occupant *occupant);   // 0x006D5280, counterpart of 006D5630; on the Mac probably DoOccupantRemoved
};
#pragma code_seg(".text$006D5200")
void OccupantList_006D5200::remove(cISC4Occupant * const &v)
{
    Nd_6D52_006D5200 *e = h;
    Nd_6D52_006D5200 *n = e->next;
    while (n != e) {
        Nd_6D52_006D5200 *nx = n->next;
        if (v == n->val) {
            Nd_6D52_006D5200 *p = n->prev;
            p->next = nx;
            nx->prev = p;
            GETA_6D52_006D5200(g_B207E4_6D52_006D5200)
            g_B207E4_6D52_006D5200->Free(n);
        }
        n = nx;
    }
}
#pragma code_seg()
#pragma code_seg(".text$006D5280")
// Drops an occupant from the park lists and takes its cost and count out of the budget line item.
void cSC4ParkManager::RemoveOccupant(cISC4Occupant *occupant)
{
	if (occupant->GetType() == 0x278128a0 && occupant->IsOccupantGroup(0x1006))
	{
		parks.remove(occupant);
		occupant->Release();
		cISC4BudgetSimulator::BudgetItem info;
		if (budgetSimulator->GetBudgetItemForPurpose(occupant->AsPropertyHolder(), 0xca639989, info))
		{
			cISC4LineItem *item = budgetSimulator->GetLineItemFromBudgetItem(info);
			if (item)
			{
				item->AddToFullExpenses(-info.cost);
				item->SetSecondaryInfoField(item->GetSecondaryInfoField() - 1);
			}
		}
	}
	if (occupant->GetType() == 0x278128a0 && occupant->IsOccupantGroup(0x1702))
	{
		group1702.remove(occupant);
		occupant->Release();
	}
}
#pragma code_seg()
