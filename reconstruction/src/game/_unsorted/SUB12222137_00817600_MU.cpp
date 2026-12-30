#include <string.h>
#include <string>
#include "gzcom.h"

#include <list>
#include "cRZString.h"

// one queued file: its name, the directory and the state of the request
struct sQueueEntry_00817600
{

	uint32_t id;
	uint32_t state;
	cRZString name;        // +0x08
	cRZString directory;   // +0x1c
	uint32_t field_0x30;
	uint32_t field_0x34;
	uint32_t context;      // +0x38
};

class cIGZLock_00817600
{
public:
	virtual void vfn_0x00_00817600();
	virtual void Lock();     // +0x04
	virtual void Unlock();   // +0x08
};

class cFileQueue_00817600
{
public:
	uint32_t Add(const cRZString *name, const cRZString *directory, uint32_t context);

private:
	void ProcessNext_00817600();                  // 0x00817580

	char pad_0x00[0xc];
	uint32_t lastID;                     // +0x0c
	char pad_0x10[0x1c - 0x10];
	cRZString defaultDirectory;          // +0x1c
	std::list<sQueueEntry_00817600> entries;      // +0x30
	char pad_0x34[0x40 - 0x34];
	cIGZLock_00817600 lock;                       // +0x40
};
#pragma code_seg(".text$00817600")
uint32_t cFileQueue_00817600::Add(const cRZString *name, const cRZString *directory, uint32_t context)
{
	if (name->size() != 0)
	{
		sQueueEntry_00817600 entry;
		if (directory && directory->size() != 0)
		{
			entry.directory = *directory;
			char last = entry.directory[entry.directory.size() - 1];
			if (last != '\\' && last != '/')
				entry.directory += '\\';
		}
		else
			entry.directory = defaultDirectory;
		entry.state = 1;
		entry.name = *name;
		entry.field_0x30 = 0;
		entry.field_0x34 = 0;
		entry.context = context;
		lock.Lock();
		entry.id = ++lastID;
		entries.push_back(entry);
		lock.Unlock();
		ProcessNext_00817600();
		return entry.id;
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
