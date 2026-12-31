#include <list>
#include "gzcom.h"
#include "cRZString.h"

// Slots and most names as in cISC4GameDataRegistry.h; the class tables give the parent as unsigned long.
class cSC4GameDataRegistry
{
public:
	// one entry of the registry; its ID in the interface is its address
	struct cEntry
	{
		cEntry(cIGZUnknown *key, const cIGZString &name, cEntry *parent, int32_t flags);   // 0x004744E0

		std::list<cEntry *> *children;
		char pad_0x04[0x24 - 0x04];
		void *context;        // +0x24
		char pad_0x28[0x30 - 0x28];
	};

	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual cEntry *GetEntryID(cIGZUnknown *key) const;   // slot 9, +0x24

	cEntry *AddChildEntry(cIGZUnknown *key, const char *name, uint32_t parentID, int32_t flags, void *context);

private:
	struct cEntryMap { cEntry *&operator[](cIGZUnknown *const &key); };

	// The null test leaves no code: the parent is used at once. Without it cl orders two instructions differently. The accessors of the
	// class (0x00473AA0 to 0x00473BB0) test the ID like this, but that this function does so is a guess.
	static cEntry *EntryFromID(uint32_t id)
	{
		if (!id)
			return 0;
		return reinterpret_cast<cEntry *>(id);
	}
	void NotifyTargets(int event, cEntry *entry);   // 0x00473D40

	char pad_0x04[0x20];
	cEntryMap mEntries;   // +0x24
};

#pragma code_seg(".text$00474A50")
// Returns the entry with the key; makes it under the parent when there is none.
cSC4GameDataRegistry::cEntry *cSC4GameDataRegistry::AddChildEntry(cIGZUnknown *key, const char *name, uint32_t parentID, int32_t flags, void *context)
{
	cEntry *entry = GetEntryID(key);
	if (entry)
		return entry;
	cEntry *parent = EntryFromID(parentID);
	entry = new cEntry(key, cRZString(name), parent, flags);
	entry->context = context;
	mEntries[key] = entry;
	parent->children->push_front(entry);
	NotifyTargets(3, entry);
	return entry;
}
#pragma code_seg()
