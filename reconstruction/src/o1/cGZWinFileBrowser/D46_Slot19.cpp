// flags: o1
// A file browser window (cGZWinFileBrowser.h).
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZString.h"

void __cdecl RZSplitPath4(const char *path, char *a, char *b, char *c, char *d);   // 0x00917BCB (name inferred)
bool __cdecl RZPathExists(cRZString *path);   // 0x0091B6CA (name inferred)

#pragma code_seg(".text$009A423E")
bool cGZWinFileBrowser::SetSelection(cIGZString *path)
{
	cRZString cur;
	char p0[0x100], p1[0x100], p2[0x100], p3[0x100];
	RZSplitPath4(path->ToChar(), p0, p1, p2, p3);
	cur = p0;
	cur.append(p1);
	if (RZPathExists(&cur))
	{
		selected.directory = cur;
		selected.name = p2;
		selected.name.append(p3);
		selected.path = selected.directory;
		selected.path.append(selected.name);
		selected.type = 2;
		currentDirectory = cur;
		layoutDirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}
#pragma code_seg()
