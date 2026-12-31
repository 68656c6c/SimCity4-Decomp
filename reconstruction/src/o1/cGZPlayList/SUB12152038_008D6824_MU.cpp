// flags: o1
// Radio / playlist code of the framework (0x8D3xxx-0x8D6xxx). Names inferred from the Mac build
// (cRZRadio, cRZDiskRadioStation, cGZPlayList).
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

// NM 008D6824 cGZPlayList::ParsePLSFormat: [playlist] .ini style: FileN= / TitleN= / LengthN= triples until NumberOfEntries=; draft, flow approximate
#pragma code_seg()

#pragma code_seg(".text$008D6824")
bool cGZPlayList::ParsePLSFormat()
{
    int count = 0;
    cRZString line;
    if (!GetLine(text, line))
        return true;
    while (true)
    {
        if (line.BeginsWith("NumberOfEntries", 15))
            break;
        if (!line.BeginsWith("File", 4))
        {
            if (!GetLine(text, line))
                return false;
            continue;
        }
        line.Erase(0, line.Find("=", 0, true) + 1);
        cRZString next;
        cRZString title;
        if (!GetLine(text, title))
            return false;
        if (title.BeginsWith("Title", 5))
            title.Erase(0, title.Find("=", 0, true) + 1);
        else
            next = title;
        cRZString lenLine;
        int length = 0;
        if (next.Strlen() == 0)
        {
            if (!GetLine(text, lenLine))
                return false;
            if (lenLine.BeginsWith("Length", 6))
                lenLine.Erase(0, lenLine.Find("=", 0, true) + 1);
            else
                next = lenLine;
            length = atoi(lenLine.ToChar());
        }
        while (next.Strlen() == 0)
        {
            if (!GetLine(text, next))
                return false;
            if (line.BeginsWith("File", 4))
                break;
        }
        MakeAbsolutePath(dir, line, line);
        entries.push_back(cGZPlayListEntry(length, title, line));
        ++count;
        line = next;
    }
    line.Erase(0, 16);
    return count == atoi(line.ToChar());
}
#pragma code_seg()
// submitted: noratheexplora
