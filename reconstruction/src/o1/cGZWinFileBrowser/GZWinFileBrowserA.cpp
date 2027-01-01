// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include <vector>
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZBuffer.h"
#include "cIGZCOM.h"
#include "cIGZGraphicSystem.h"
#include "cIGZString.h"
#include "cIGZWinCtrlMgr.h"
#include "cRZRect.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$009A0EAD")
bool cGZWinFileBrowser::LoadDefaultIcon(uint32_t index)
{
	cIGZBuffer *surf = 0;
	bool result = false;
	if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)&surf))
	{
		cIGZGraphicSystem *gs = RZGetGraphicSystem();
		if (gs)
			gs->CreateBuffer(&surf);
	}
	if (surf)
	{
		if (surf->Init(0x12, 0x11, cGZBufferColorType(3)))
		{
			cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
			cRZRect dst(0, 0, 0x12, 0x11);
			cIGZBuffer *effect;
			if (ctrlMgr && (effect = ctrlMgr->SystemBMP(0xA8963EEA)) != 0)
			{
				cRZRect src(index * 18, 0, index * 18 + 0x12, 0x11);
				if (surf->Lock(0x8010))
				{
					surf->Blt(effect, src, dst, 0);
					surf->Unlock(0x8010);
				}
				surf->SetTransparency(MakeFillColor(0xFF, 0, 0xFF));
			}
			else
				CreateDefaultIcon(index, surf, &dst);
			SetIconBuffer(index, surf);
			result = true;
		}
		surf->Release();
	}
	return result;
}
#pragma code_seg()
#pragma code_seg(".text$009A18F5")
bool cGZWinFileBrowser::GetFilter(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	if (filterIndex < filterSets.size())
	{
		std::vector<FilterEntry *> &list = filterSets[filterIndex];
		if (index < list.size())
		{
			FilterEntry *e = list[index];
			name->FromChar(e->pattern.data(), e->pattern.size());
			*object = e->icon;
			*value = e->value;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009A2E26")
bool cGZWinFileBrowser::RemoveFilter(cIGZString *name, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	if (filterIndex < filterSets.size())
	{
		std::vector<FilterEntry *> &list = filterSets[filterIndex];
		std::vector<FilterEntry *>::iterator end = list.end();
		for (std::vector<FilterEntry *>::iterator it = list.begin(); it != end; ++it)
		{
			FilterEntry *e = *it;
			if (name->IsEqual(&e->pattern, true))
			{
				if (e->icon)
					e->icon->Release();
				e->Destroy(1);
				list.erase(it);
				layoutDirty = true;
				InvalidateSelfAndParents();
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$009A2FCE")
bool cGZWinFileBrowser::RemoveFilter(uint32_t value, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	if (filterIndex < filterSets.size())
	{
		std::vector<FilterEntry *> &list = filterSets[filterIndex];
		std::vector<FilterEntry *>::iterator it = list.begin();
		std::vector<FilterEntry *>::iterator end = list.end();
		for (; it != end; ++it)
		{
			FilterEntry *e = *it;
			if (e->value == value)
			{
				if (e->icon)
					e->icon->Release();
				e->Destroy(1);
				list.erase(it);
				layoutDirty = true;
				InvalidateSelfAndParents();
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
#pragma code_seg(".text$009A3447")
bool cGZWinFileBrowser::HandleFileListDoubleClick(uint32_t index)
{
	if (index < entries.size())
	{
		FileListEntry *e = entries[index];
		switch (e->type)
		{
		case 0xBAA88501:
			Slot30();
			break;
		case 0xBAA88502:
			{
				cRZString path(currentDirectory);
				path.append(e->name);
				path.push_back('\\');
				ChangeDirectory(&path);
			}
			break;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
