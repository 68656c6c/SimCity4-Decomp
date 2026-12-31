#include <string>
#include <vector>
#include <list>
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZAutoRefCount.h"
#include "cIGZPersistResourceManager.h"
#include "cSLString.h"
#include "cISCPropertyHolder.h"
#include "cIGZWinCombo.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4NeighborDeal.h"
#include "cISC4RegionalCity.h"

class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual cIGZWin* GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void** ppv);   // 0x90
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void* ppv);   // 0x94
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void vfn_0xa8();
	virtual void vfn_0xac();
	virtual void vfn_0xb0();
	virtual void vfn_0xb4();
	virtual void vfn_0xb8();
	virtual void vfn_0xbc();
	virtual void vfn_0xc0();
	virtual void vfn_0xc4();
	virtual void vfn_0xc8();
	virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual void SetSize(uint32_t w, uint32_t h);   // 0xd4
	virtual void vfn_0xd8();
	virtual void vfn_0xdc();
	virtual void vfn_0xe0();
	virtual void vfn_0xe4();
	virtual void vfn_0xe8();
	virtual void vfn_0xec();
	virtual void vfn_0xf0();
	virtual void vfn_0xf4();
	virtual void vfn_0xf8();
	virtual void vfn_0xfc();
	virtual void vfn_0x100();
	virtual void vfn_0x104();
	virtual void vfn_0x108();
	virtual void vfn_0x10c();
	virtual void SetFlag(uint32_t flag, bool on);   // 0x110
	virtual void vfn_0x114();
	virtual void vfn_0x118();
	virtual void vfn_0x11c();
	virtual void vfn_0x120();
	virtual void vfn_0x124();
	virtual void SetCaption(const cRZString& text);   // 0x128
	virtual void vfn_0x12c();
	virtual void vfn_0x130();
	virtual void vfn_0x134();
	virtual void vfn_0x138();
	virtual void vfn_0x13c();
	virtual void vfn_0x140();
	virtual void vfn_0x144();
	virtual void vfn_0x148();
	virtual void vfn_0x14c();
	virtual void vfn_0x150();
	virtual void vfn_0x154();
	virtual void SetNotificationTarget(cIGZWin* target);   // 0x158
};
typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborDeal> > > DealList;

class cIGZPersistResource
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual cISCPropertyHolder* GetPropertyHolder();   // 0x1c
};
class cISC4NeighborsSimulator_0077DAB0
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual bool ProposeDeals(DealList& list, bool addToSim);   // 0x64
	virtual void vfn_0x68();
	virtual void vfn_0x6c(int flag);   // 0x6c
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void FindDeals(int32_t dealType, DealList& list);   // 0x78
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual double GetDealMaxAmount(int32_t dealType, const cISC4RegionalCity* city);   // 0x90
};
class cISC4City
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void vfn_0xa8();
	virtual void vfn_0xac();
	virtual void vfn_0xb0();
	virtual void vfn_0xb4();
	virtual void vfn_0xb8();
	virtual void vfn_0xbc();
	virtual void vfn_0xc0();
	virtual void vfn_0xc4();
	virtual void vfn_0xc8();
	virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual void vfn_0xd4();
	virtual void vfn_0xd8();
	virtual void vfn_0xdc();
	virtual void vfn_0xe0();
	virtual void vfn_0xe4();
	virtual void vfn_0xe8();
	virtual void vfn_0xec();
	virtual void vfn_0xf0();
	virtual void vfn_0xf4();
	virtual cISC4NeighborsSimulator_0077DAB0* GetNeighborsSimulator();   // 0xf8
};
class cISC4BudgetSimulator
{
public:
	virtual bool QueryInterface(uint32_t riid, void** ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual __int64 GetNeighborIncome();   // 0x80
	virtual __int64 GetNeighborExpense();   // 0x84
};

struct BudgetItem     // one line item of the department list
{
	uint32_t kind;
	cRZAutoRefCount<cISC4NeighborDeal> item;
};
struct ActiveDeal     // neighbor and kind of a deal that is in force
{
	uint32_t neighborID;
	uint32_t kind;
	ActiveDeal(uint32_t neighbor, uint32_t k) : neighborID(neighbor), kind(k) {}
};
struct BudgetRow      // control id of a table row and what it stands for
{
	uint32_t id;
	__int64 value;
	cRZAutoRefCount<cISC4NeighborDeal> item;
};

void FormatMoney(__int64 value, cRZString& out);    // 0x005F9AB0
bool GetPropertyFloat(cISCPropertyHolder* props, uint32_t id, float* out);   // 0x005FD4F0
bool GetPropertyInt(cISCPropertyHolder* props, uint32_t id, int* out);       // 0x005FD450
extern cIGZPersistResourceManager* DAT_00b43ca8;
extern cISC4City* DAT_00b43cec;
extern cISC4BudgetSimulator* DAT_00b43d8c;

class cSC4SubBudgetWindow
{
public:
	void* vtable;                          // 0x00
	char pad_0x04[0x0c];
	cRZAutoRefCount<cIGZWin> win;          // 0x10
	char pad_0x14[0x3c];
	std::vector<BudgetRow> rows;           // 0x50
	std::vector<ActiveDeal> activeDeals;   // 0x5c
	std::vector<BudgetItem> items;         // 0x68
	char pad_0x74[0x0c];
	int height;                             // 0x80
	int width;                            // 0x84
	int rowHeight;                         // 0x88
	int pad_0x8c;
	__int64 total;                         // 0x90
	int incomeY;                           // 0x98
	int expenseY;                          // 0x9c
	char pad_0xa0[0x18];
	cRZString incomeCaption;               // 0xb8
	cRZString incomeAmountCaption;         // 0xcc
	cRZString expenseCaption;              // 0xe0
	cRZString expenseAmountCaption;        // 0xf4
	cRZString totalCaption;                // 0x108
	uint32_t incomeScroll;                 // 0x11c
	uint32_t expenseScroll;                // 0x120
	uint32_t incomeRows;                   // 0x124
	uint32_t expenseRows;                  // 0x128
	int pad_0x12c;
	DealList deals;                // 0x130

	void add_image_button2(cIGZWin* parent, uint32_t id, int x, int y, uint32_t imageID, int a6, int a7);   // 0x0077B960
	void set_comboBox(cIGZWin* parent, uint32_t id, uint32_t kind, cISC4NeighborDeal* item, int format, int state, BudgetRow* row);   // 0x0077DAB0
	int add_text(cIGZWin* parent, uint32_t id, int x, int y, const cRZString& text, int alignment, uint32_t style, int r, int g, int b);   // 0x00779660
	void add_image(uint32_t imageID, int x, int y, cIGZWin* parent, uint32_t id);   // 0x0077A250
	void add_comboBox(cIGZWin* parent, uint32_t id, int x, int y, int enabled);     // 0x007798C0
	void add_background(cIGZWin* parent, uint32_t incomeCount, uint32_t expenseCount);   // 0x0077A6F0
	void add_message(cIGZWin* parent, const cRZString& title, const cRZString& text);   // 0x0077BEC0
	void initNeighborBudget(cIGZWin* w);
};

// integrated function; its visible body lets cl keep the BudgetRow locals of the callers in registers
#pragma code_seg(".text$0077DAB0")
void cSC4SubBudgetWindow::set_comboBox(cIGZWin* parent, uint32_t comboID, uint32_t type, cISC4NeighborDeal* item, int format, int mode, BudgetRow* row)
{
	cISC4City* sim = DAT_00b43cec;
	cRZAutoRefCount<cIGZPersistResource> res;
	cGZPersistResourceKey key;
	key.type = 0x6534284a;
	key.group = 0x7a4a8458;
	key.instance = 0x6a469021;
	unsigned int selected = 0;
	DAT_00b43ca8->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&res), 0, 0);
	float scale = 1.0f;
	cGZPersistResourceKey key2;
	key2.type = 0x6534284a;
	key2.group = 0xe7e2c2db;
	key2.instance = 0xc911e35b;
	cIGZPersistResource* res2;
	if (DAT_00b43ca8->GetResource(key2, 0xa52160f5, reinterpret_cast<void **>(&res2), 0, 0))
	{
		cISCPropertyHolder* holder = res2->GetPropertyHolder();
		GetPropertyFloat(holder, 0x9135482, &scale);
	}
	cRZAutoRefCount<cIGZWinCombo> combo;
	if (parent->GetChildAsRecursive(comboID, 0x412ce496, &combo))
	{
		int count = (int)sim->GetNeighborsSimulator()->GetDealMaxAmount(type, item->GetCityOnOtherSideOfConnection());
		if (count <= 0)
			count = item->GetAmount();
		int step = count / 10;
		int minval = 0;
		cRZAutoRefCount<cISCPropertyHolder> props(res->GetPropertyHolder());
		switch (type)
		{
		case 0x4773ffe0:
		case 0x4773ffe1:
			GetPropertyInt(props, 0xea46932c, &minval);
			break;
		case 0x4773ffe2:
		case 0x4773ffe3:
			GetPropertyInt(props, 0x6a469337, &minval);
			break;
		case 0x4773ffe4:
		case 0x4773ffe5:
			GetPropertyInt(props, 0x8a46933d, &minval);
			break;
		}
		props = 0;
		if (step < minval)
			step = minval;
		combo->AsIGZWin()->SetFlag(2, true);
		combo->RemoveAllStrings();
		item->SetIncAmount2(0);
		if (mode == 0)
		{
			combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0xca5793c0, 1)), -2);
			selected = 0;
			item->SetIncAmount(step);
		}
		else if (mode == 2)
		{
			combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0xca5793c1, 1)), -2);
			combo->SetSelection(0, 0);
			combo->AsIGZWin()->SetFlag(2, false);
			return;
		}
		else if (!item->CheckFlagsOr(0x300))
		{
			combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0x2a5794a0, 1)), -2);
			step = item->GetIncAmount();
			if ((step == item->GetAmount() && step > minval) || step == 0)
			{
				step = count / 10;
				item->SetIncAmount(step);
				if (step == 0)
				{
					combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0xca5793c1, 1)), -2);
					combo->SetSelection(step, step);
					combo->AsIGZWin()->SetFlag(2, false);
					return;
				}
			}
			selected = item->GetAmount() / step;
		}
		else
		{
			combo->InsertString(cRZString(cSLString(0x6a3ff01c, 0x2a5794a0, 1)), -2);
			step = item->GetAmount();
			count = item->GetAmount();
			item->SetIncAmount(step);
			item->SetIncAmount2(step);
			selected = 1;
		}
		if ((unsigned int)count < step * selected)
			count = step * selected;
		if (count < step)
			count = step;
		if (item->GetAmount() != 0 && (unsigned int)(count / item->GetIncAmount()) > 15)
		{
			__int64 tenth = count / 10;
			item->SetIncAmount2((int)tenth);
			int i;
			for (i = step; i <= item->GetAmount(); i += step)
			{
				cRZString text;
				switch (format)
				{
				case 2:
					text.Sprintf("%d", (int)(i * scale));
					break;
				case 1:
					text.Sprintf(cSLString(0x6a3ff01c, 0x6a579c00, 1).ToChar(), i);
					break;
				case 0:
					text.Sprintf(cSLString(0x6a3ff01c, 0xaa579b3a, 1).ToChar(), i);
					break;
				}
				if (i >= 0)
					combo->InsertString(text, -2);
			}
			for (i = (int)tenth; i <= count; i += (int)tenth)
			{
				if (i > item->GetAmount())
				{
				cRZString text;
				switch (format)
				{
				case 2:
					text.Sprintf("%d", (int)(i * scale));
					break;
				case 1:
					text.Sprintf(cSLString(0x6a3ff01c, 0x6a579c00, 1).ToChar(), i);
					break;
				case 0:
					text.Sprintf(cSLString(0x6a3ff01c, 0xaa579b3a, 1).ToChar(), i);
					break;
				}
				if (i >= 0)
					combo->InsertString(text, -2);
				}
			}
		}
		else
		{
			for (int i = step; i <= count; i += step)
			{
				cRZString text;
				switch (format)
				{
				case 2:
					text.Sprintf("%d", (int)(i * scale));
					break;
				case 1:
					text.Sprintf(cSLString(0x6a3ff01c, 0x6a579c00, 1).ToChar(), i);
					break;
				case 0:
					text.Sprintf(cSLString(0x6a3ff01c, 0xaa579b3a, 1).ToChar(), i);
					break;
				}
				if (i >= 0)
					combo->InsertString(text, -2);
			}
		}
	}
	combo->SetSelection(selected, 0);
}
#pragma code_seg()

#pragma code_seg(".text$0077E600")
void cSC4SubBudgetWindow::initNeighborBudget(cIGZWin* w)
{
	uint32_t comboID = 0xabce100;
	uint32_t buttonID = 0xabce200;
	__int64 sumE1 = 0;
	__int64 sumE0 = 0;
	__int64 sumE3 = 0;
	__int64 sumE2 = 0;
	__int64 sumE4 = 0;
	__int64 sumE5 = 0;
	cISC4City* city = DAT_00b43cec;
	cRZString money;
	int counted;
	DealList::iterator it;
	incomeRows = 0;
	expenseRows = 0;
	city->GetNeighborsSimulator()->vfn_0x6c(1);
	rows.clear();
	activeDeals.clear();
	items.clear();
	deals.clear();
	city->GetNeighborsSimulator()->ProposeDeals(deals, true);
	for (it = deals.begin(); it != deals.end(); ++it)
		(*it)->GetType();
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe1, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			incomeRows++;
		}
		incomeRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe1;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE1 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe1));
		}
	}
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe0, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			expenseRows++;
		}
		expenseRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe0;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE0 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe0));
		}
	}
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe3, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			incomeRows++;
		}
		incomeRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe3;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE3 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe3));
		}
	}
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe2, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			expenseRows++;
		}
		expenseRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe2;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE2 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe2));
		}
	}
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe5, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			incomeRows++;
		}
		incomeRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe5;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE5 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe5));
		}
	}
	deals.clear();
	counted = 0;
	city->GetNeighborsSimulator()->FindDeals(0x4773ffe4, deals);
	for (it = deals.begin(); it != deals.end(); ++it)
	{
		cISC4NeighborDeal* item = *it;
		if (!counted)
		{
			counted = 1;
			expenseRows++;
		}
		expenseRows++;
		BudgetItem entry;
		entry.kind = 0x4773ffe4;
		entry.item = item;
		items.push_back(entry);
		if (item->GetFlags() & 2)
		{
			sumE4 += item->GetCost();
			item->SetLastAmount(item->GetAmount());
			item->SetLastIncAmount(item->GetIncAmount());
			activeDeals.push_back(ActiveDeal(item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber(), 0x4773ffe4));
		}
	}
	deals.clear();
	uint32_t incomeShown = incomeRows;
	uint32_t expenseShown = expenseRows;
	cRZString title(cSLString(0x6a3ff01c, 0x2a579ad2, 1));
	if (incomeRows == 0 && expenseRows == 0)
	{
		cSLString text(0x6a3ff01c, 0xca5cb52d, 1);
		add_message(w, title, text);
		return;
	}
	if (incomeShown > 9)
		incomeShown = 9;
	if (expenseShown > 9)
		expenseShown = 9;
	add_background(w, incomeShown, expenseShown);
	add_text(win, 0xabcde00, 20, 8, title, 0, 0x4a809916, 0x44, 0x55, 0x66);
	int headerDone;
	uint32_t ctl = 0xabcde01;
	int incomeTop = incomeY;
	int expenseTop = expenseY;
	uint32_t shown;
	if (incomeRows)
	{
		uint32_t i;
		total = 0;
		add_text(win, ctl++, 18, incomeTop - rowHeight - 2, incomeCaption, 0, 0xea85d304, 0x44, 0x55, 0x66);
		add_text(win, ctl++, width - 38, incomeY - rowHeight - 2, incomeAmountCaption, 6, 0xea85d304, 0x44, 0x55, 0x66);
		shown = 0;
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe1)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, incomeY, cSLString(0x6a3ff01c, 0x4a579570, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, incomeY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE1, money);
						add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d306, 0x44, 0x55, 0x66);
						add_image(0x140155b9, 206, incomeY, w, buttonID);
						add_comboBox(w, comboID, 218, incomeY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						incomeY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, incomeY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, incomeY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d305, 0x44, 0x55, 0x66);
					add_image(0x140155b9, 206, incomeY, w, buttonID);
					add_comboBox(w, comboID, 218, incomeY + 1, 1);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (uint32_t j = 0; j < activeDeals.size(); j++)
					{
						if (activeDeals[j].kind == 0x4773ffe0 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe1, item, 0, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					incomeY += rowHeight;
					shown++;
				}
			}
		}
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe3)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, incomeY, cSLString(0x0a554ae8, 0x0a6cd8f9, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, incomeY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE3, money);
						add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d306, 0x44, 0x55, 0x66);
						add_image(0x140155b9, 206, incomeY, w, buttonID);
						add_comboBox(w, comboID, 218, incomeY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						incomeY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, incomeY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, incomeY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d305, 0x44, 0x55, 0x66);
					add_image(0x140155b9, 206, incomeY, w, buttonID);
					add_comboBox(w, comboID, 218, incomeY + 1, 0);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (int j = 0, count = activeDeals.size(); j < count; j++)
					{
						if (activeDeals[j].kind == 0x4773ffe2 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe3, item, 1, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					incomeY += rowHeight;
					shown++;
				}
			}
		}
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe5)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, incomeY, cSLString(0x6a3ff01c, 0x4a579c5b, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, incomeY, cSLString(0x6a3ff01c, 0x6a579ca4, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE5, money);
						add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d306, 0x44, 0x55, 0x66);
						add_image(0x140155b9, 206, incomeY, w, buttonID);
						add_comboBox(w, comboID, 218, incomeY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						incomeY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, incomeY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, incomeY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d305, 0x44, 0x55, 0x66);
					add_image(0x140155b9, 206, incomeY, w, buttonID);
					add_comboBox(w, comboID, 218, incomeY + 1, 0);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (uint32_t j = 0; j < activeDeals.size(); j++)
					{
						if (activeDeals[j].kind == 0x4773ffe4 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe5, item, 2, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					incomeY += rowHeight;
					shown++;
				}
			}
		}
		if (!(incomeShown & 1))
			incomeY += rowHeight;
		add_text(win, ctl++, 250, incomeY, totalCaption, 0, 0xea85d304, 0x44, 0x55, 0x66);
		total = DAT_00b43d8c->GetNeighborIncome();
		FormatMoney(total, money);
		add_text(win, ctl++, width - 38, incomeY, money, 6, 0xea85d304, 0, 0x66, 0);
	}
	shown = 0;
	if (expenseRows)
	{
		uint32_t i;
		total = 0;
		add_text(win, ctl++, 18, expenseY - rowHeight - 2, expenseCaption, 0, 0xea85d304, 0x44, 0x55, 0x66);
		add_text(win, ctl++, width - 38, expenseY - rowHeight - 2, expenseAmountCaption, 6, 0xea85d304, 0x44, 0x55, 0x66);
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe0)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, expenseY, cSLString(0x6a3ff01c, 0x4a579570, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, expenseY, cSLString(0x6a3ff01c, 0xea579e1a, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE0, money);
						add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d306, 0x77, 0, 0);
						add_image(0x140155b8, 206, expenseY, w, buttonID);
						add_comboBox(w, comboID, 218, expenseY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						expenseY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, expenseY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, expenseY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d305, 0x77, 0, 0);
					add_image(0x140155b8, 206, expenseY, w, buttonID);
					add_comboBox(w, comboID, 218, expenseY + 1, 0);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (uint32_t j = 0; j < activeDeals.size(); j++)
					{
						if (activeDeals[j].kind == 0x4773ffe1 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe0, item, 0, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					expenseY += rowHeight;
					shown++;
				}
			}
		}
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe2)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, expenseY, cSLString(0x0a554ae8, 0x0a6cd8f9, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, expenseY, cSLString(0x6a3ff01c, 0xea579e1a, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE2, money);
						add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d306, 0x77, 0, 0);
						add_image(0x140155b8, 206, expenseY, w, buttonID);
						add_comboBox(w, comboID, 218, expenseY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						expenseY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, expenseY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, expenseY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d305, 0x77, 0, 0);
					add_image(0x140155b8, 206, expenseY, w, buttonID);
					add_comboBox(w, comboID, 218, expenseY + 1, 0);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (uint32_t j = 0; j < activeDeals.size(); j++)
					{
						if (activeDeals[j].kind == 0x4773ffe3 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe2, item, 1, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					expenseY += rowHeight;
					shown++;
				}
			}
		}
		headerDone = 0;
		for (i = 0; i < items.size(); i++)
		{
			cRZAutoRefCount<cISC4NeighborDeal> item(items[i].item);
			if (items[i].kind == 0x4773ffe4)
			{
				if (!headerDone)
				{
					headerDone = 1;
					if (shown < 9)
					{
						add_text(win, ctl++, 18, expenseY, cSLString(0x6a3ff01c, 0x4a579c5b, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						add_text(win, ctl++, 218, expenseY, cSLString(0x6a3ff01c, 0x8a579e78, 1), 0, 0xea85d306, 0x44, 0x55, 0x66);
						FormatMoney(sumE4, money);
						add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d306, 0x77, 0, 0);
						add_image(0x140155b8, 206, expenseY, w, buttonID);
						add_comboBox(w, comboID, 218, expenseY + 1, 0);
						BudgetRow row;
						row.id = comboID;
						row.item = item;
						rows.push_back(row);
						w->GetChildWindowFromIDRecursive(buttonID)->SetFlag(1, false);
						buttonID++;
						w->GetChildWindowFromIDRecursive(comboID)->SetFlag(1, false);
						comboID++;
						expenseY += rowHeight;
						shown++;
					}
				}
				if (shown < 9)
				{
					cRZString name;
					item->GetCityOnOtherSideOfConnection()->GetCityName(name);
					add_text(win, ctl++, 18, expenseY, name, 0, 0xea85d305, 0x44, 0x55, 0x66);
					add_text(win, ctl, 218, expenseY, cSLString(0x6a3ff01c, 0xca579b63, 1), 0, 0xea85d305, 0x44, 0x55, 0x66);
					win->GetChildWindowFromIDRecursive(ctl++)->SetFlag(1, false);
					__int64 amount = item->GetCost();
					if (!(item->GetFlags() & 2))
						amount = 0;
					FormatMoney(amount, money);
					add_text(win, ctl++, width - 38, expenseY, money, 6, 0xea85d305, 0x77, 0, 0);
					add_image(0x140155b8, 206, expenseY, w, buttonID);
					add_comboBox(w, comboID, 218, expenseY + 1, 0);
					BudgetRow row;
					row.id = comboID;
					row.item = item;
					int state = 0;
					if ((item->GetFlags() & 2) && !(item->GetFlags() & 4))
						state = 1;
					for (uint32_t j = 0; j < activeDeals.size(); j++)
					{
						if (activeDeals[j].kind == 0x4773ffe5 && item->GetCityOnOtherSideOfConnection()->GetCitySerialNumber() == activeDeals[j].neighborID)
							state = 2;
					}
					set_comboBox(w, comboID, 0x4773ffe4, item, 2, state, &row);
					rows.push_back(row);
					buttonID++;
					comboID++;
					expenseY += rowHeight;
					shown++;
				}
			}
		}
		if (!(expenseShown & 1))
			expenseY += rowHeight;
		add_text(win, ctl++, 250, expenseY, totalCaption, 0, 0xea85d304, 0x44, 0x55, 0x66);
		total = DAT_00b43d8c->GetNeighborExpense();
		FormatMoney(total, money);
		add_text(win, ctl, width - 38, expenseY, money, 6, 0xea85d304, 0x77, 0, 0);
	}
	add_image_button2(w, 0x67, 14, height - 0x28, 0x144161eb, 0, 1);
	w->GetChildWindowFromIDRecursive(0x67)->SetSize(180, 30);
	w->GetChildWindowFromIDRecursive(0x167)->SetSize(180, 30);
	w->GetChildWindowFromIDRecursive(0x67)->SetCaption(cRZString(cSLString(0x0a554ae8, 0x2a6cd8fd, 1)));
	w->GetChildWindowFromIDRecursive(0x67)->SetNotificationTarget(w);
	add_image_button2(w, 0xcf, width - 0xc3, height - 0x28, 0x144161eb, 0, 1);
	w->GetChildWindowFromIDRecursive(0xcf)->SetSize(180, 30);
	w->GetChildWindowFromIDRecursive(0x1cf)->SetSize(180, 30);
	w->GetChildWindowFromIDRecursive(0xcf)->SetCaption(cRZString(cSLString(0x6a231eaa, 0x6a56b0bb, 1)));
	w->GetChildWindowFromIDRecursive(0xcf)->SetNotificationTarget(w);
	add_image_button2(w, 0x451, width - 0x21, incomeTop + 4, 0x140155cb, 0, 0);
	w->GetChildWindowFromIDRecursive(0x451)->SetNotificationTarget(w);
	add_image_button2(w, 0x452, width - 0x21, incomeTop + rowHeight * 8 + 4, 0x140155cc, 0, 0);
	w->GetChildWindowFromIDRecursive(0x452)->SetNotificationTarget(w);
	add_image_button2(w, 0x453, width - 0x21, expenseTop + 4, 0x140155cb, 0, 0);
	w->GetChildWindowFromIDRecursive(0x453)->SetNotificationTarget(w);
	add_image_button2(w, 0x454, width - 0x21, expenseTop + rowHeight * 8 + 4, 0x140155cc, 0, 0);
	w->GetChildWindowFromIDRecursive(0x454)->SetNotificationTarget(w);
	w->GetChildWindowFromIDRecursive(0x451)->SetFlag(1, false);
	if (incomeRows <= 9)
		w->GetChildWindowFromIDRecursive(0x452)->SetFlag(1, false);
	w->GetChildWindowFromIDRecursive(0x453)->SetFlag(1, false);
	if (expenseRows <= 9)
		w->GetChildWindowFromIDRecursive(0x454)->SetFlag(1, false);
}
#pragma code_seg()
// @place 0077D7E0 ?_M_insert_overflow@?$vector@UBudgetItem@@V?$allocator@UBudgetItem@@@_STL@@@_STL@@IAEXPAUBudgetItem@@ABU3@ABU__false_type@2@I_N@Z
// @place 0077E5A0 ?push_back@?$vector@UBudgetRow@@V?$allocator@UBudgetRow@@@_STL@@@_STL@@QAEXABUBudgetRow@@@Z
