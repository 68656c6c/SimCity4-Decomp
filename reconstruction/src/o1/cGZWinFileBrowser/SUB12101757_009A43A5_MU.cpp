// flags: o1
// cGZWinFileBrowser_009A43A5: fills the selection record and refreshes the path from the file name edit field.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct sStdStr_009A43A5
{
	char *b, *e, *c;
	sStdStr_009A43A5 &Append(const sStdStr_009A43A5 *s);   // 0x00408C20
};
struct sStrBase_009A43A5 { virtual bool QueryInterface(uint32_t riid, void **ppvObj); };
struct cStrX_009A43A5 : sStrBase_009A43A5, sStdStr_009A43A5
{
	uint32_t refCount;
	cStrX_009A43A5 &Assign(const void *src);   // 0x00424380
};
struct cGZFileBrowserSelection_009A43A5
{
	uint32_t type;
	uint32_t flags;
	cIGZString *path;
	cIGZString *dir;
	cIGZString *file;
};
template <int N> struct Idx_009A43A5 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009A43A5<N>); };
template <> struct Fill<0> {};
struct cFileEdit_009A43A5 : Fill<0xb4 / 4> { virtual void GetText(cRZString *out); };
class cGZWinFileBrowser_009A43A5
{
public:
	virtual bool Slot0_009A43A5();
	bool GetSelection(cGZFileBrowserSelection_009A43A5 *out);
	char pad_0x4[0x100 - 4];
	cFileEdit_009A43A5 *fileEdit;     // +0x100
	char pad_0x104[0x320 - 0x104];
	uint32_t selType;        // +0x320
	uint32_t selFlags;       // +0x324
	cStrX_009A43A5 selPath;           // +0x328
	cStrX_009A43A5 selDir;            // +0x33c
	cStrX_009A43A5 selFile;           // +0x350
};

#define UPDATE \
	selFile.Assign(&tmp); \
	selPath.Assign(&selDir); \
	selPath.Append(&selFile);
#pragma code_seg(".text$009A43A5")
bool cGZWinFileBrowser_009A43A5::GetSelection(cGZFileBrowserSelection_009A43A5 *out)
{
	out->type = selType;
	out->flags = selFlags;
	out->path = (cIGZString *)&selPath;
	out->dir = (cIGZString *)&selDir;
	out->file = (cIGZString *)&selFile;
	if (fileEdit)
	{
		cRZString tmp;
		fileEdit->GetText(&tmp);
		if (selType == 2)
		{
			UPDATE
		}
		else if (!tmp.empty())
		{
			UPDATE
			out->type = 2;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: e9-a; model claude-fable-5-2
