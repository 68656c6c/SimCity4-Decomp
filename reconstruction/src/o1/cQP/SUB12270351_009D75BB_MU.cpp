// flags: o1
// cGZWinFolders_009D75BB::SetSelectedFolder (class tables, slots 5 and 6), by name and by id: the folder that
// accepts the selection moves to the front of the list, the ones before it are deselected.
#include <list>
#include "gzcom.h"
#include "cIGZString.h"

// (slot names inferred)
class cIGZWinFolder_009D75BB : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009D75BB(); virtual void vfn_0x10_009D75BB(); virtual void vfn_0x14_009D75BB(); virtual void vfn_0x18_009D75BB();
	virtual void Deselect();                        // +0x1c
	virtual void vfn_0x20_009D75BB(); virtual void vfn_0x24_009D75BB(); virtual void vfn_0x28_009D75BB();
	virtual bool Select(const cIGZString &name);    // +0x2c
	virtual bool SelectByID(uint32_t id);           // +0x30
};

class cIGZWinFolders_009D75BB : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009D75BB(); virtual void vfn_0x10_009D75BB();
	virtual bool SetSelectedFolder(const cIGZString &name);   // +0x14
	virtual bool SetSelectedFolderByID(uint32_t id);          // +0x18
	virtual void vfn_0x1c_009D75BB(); virtual void vfn_0x20_009D75BB(); virtual void vfn_0x24_009D75BB(); virtual void vfn_0x28_009D75BB(); virtual void vfn_0x2c_009D75BB();
	virtual void RecalcTabs_009D75BB();                                   // +0x30
};

class cGZWinFolders_009D75BB : public cIGZWinFolders_009D75BB
{
public:
	virtual bool SetSelectedFolder(const cIGZString &name);
	virtual bool SetSelectedFolderByID(uint32_t id);

private:
	char pad_0x04[0xe0 - 4];
	std::list<cIGZWinFolder_009D75BB *> folders;   // +0xe0
	char pad_0xe4[0xf4 - 0xe4];
	bool dirty;                           // +0xf4
};

#pragma code_seg(".text$009D75BB")
bool cGZWinFolders_009D75BB::SetSelectedFolderByID(uint32_t id)
{
	if (dirty)
		RecalcTabs_009D75BB();
	bool found = false;
	for (std::list<cIGZWinFolder_009D75BB *>::iterator it = folders.begin(); it != folders.end(); ++it)
	{
		cIGZWinFolder_009D75BB *folder = *it;
		if (folder->SelectByID(id))
		{
			folders.remove(folder);
			folders.push_front(folder);
			found = true;
			break;
		}
		folder->Deselect();
	}
	return found;
}
#pragma code_seg()

#pragma code_seg(".text$009D762C")
bool cGZWinFolders_009D75BB::SetSelectedFolder(const cIGZString &name)
{
	if (dirty)
		RecalcTabs_009D75BB();
	bool found = false;
	for (std::list<cIGZWinFolder_009D75BB *>::iterator it = folders.begin(); it != folders.end(); ++it)
	{
		cIGZWinFolder_009D75BB *folder = *it;
		if (folder->Select(name))
		{
			folders.remove(folder);
			folders.push_front(folder);
			found = true;
			break;
		}
		folder->Deselect();
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
