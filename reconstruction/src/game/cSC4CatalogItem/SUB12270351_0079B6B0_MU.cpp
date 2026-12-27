// codegen-only: string constructor inline and string interfaces without a vtable store; each was removed alone in
// this file (0.684 and 0.024 without it).
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "models/RZString.h"

// Slots from the class tables (vtable 00AB6FE4); offsets from the integrated getters.
class cSC4CatalogItem_0079B6B0
{
public:
	cSC4CatalogItem_0079B6B0();
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual const cIGZString *GetName_0079B6B0() const;
	virtual const cIGZString *GetDescription_0079B6B0() const;
	virtual int GetCost_0079B6B0() const;
	virtual cIGZUnknown *GetIcon_0079B6B0() const;
	virtual uint32_t GetItemType_0079B6B0() const;
	virtual uint32_t GetItemID_0079B6B0() const;
	virtual bool GetEnabled_0079B6B0() const;
	virtual void SetEnabled_0079B6B0(bool value);
	~cSC4CatalogItem_0079B6B0();
protected:
	cRZString name;   // +0x04
	cRZString description;   // +0x18
	int cost_0079B6B0;   // +0x2C
	cRZAutoRefCount<cIGZUnknown> icon;   // +0x30
	uint32_t itemType_0079B6B0;   // +0x34
	uint32_t itemID_0079B6B0;   // +0x38
	uint32_t refCount;   // +0x3C
	bool enabled;   // +0x40
};
#pragma code_seg(".text$0079B6B0")
cSC4CatalogItem_0079B6B0::cSC4CatalogItem_0079B6B0()
	: cost_0079B6B0(0), itemType_0079B6B0(0), itemID_0079B6B0(0), refCount(0), enabled(true)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
