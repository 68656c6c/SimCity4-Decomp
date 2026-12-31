// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio_008D66C9, cRZDiskRadioStation_008D66C9, cGZPlayList).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <new>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPlayList.h"

void RZPathFileName_008D66C9(cRZString *path, cRZString *name, int flag);   // 0x0091A93D (cdecl)

// the object at +0x40 of a disk station is its song

#define B(o) (*(uint8_t *)((char *)this + (o)))
#define W(o) (*(uint32_t *)((char *)this + (o)))
#define STR(o) (*(cRZString *)((char *)this + (o)))

// cRZRadio is also reached through its cIGZRadio part at +0x1C
// and through its message sink at +0x20
#pragma code_seg(".text$008D66C9")
bool cGZPlayList::ParseM3UFormat()
{
    for (;;)
    {
        cRZString line;
        if (!GetLine(text, line))
        {
            return true;
        }
        if (line.Find(":", 0, true) == 0 && line.Find("\\\\", 0, true) == 0)
        {
            line = path + line;
        }
        cRZString title;
        RZPathFileName_008D66C9(&line, &title, 0);
        MakeAbsolutePath(dir, line, line);
        entries.push_back(cGZPlayListEntry(0, title, line));
    }
}
#pragma code_seg()
// submitted: e5-b; model claude-fable-5-2
