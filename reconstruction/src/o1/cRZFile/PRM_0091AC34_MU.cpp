// flags: o1
// File time, temp path, volume name, wildcard string match.
#include <windows.h>
#include <time.h>
#include <sys/stat.h>
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "cRZString.h"

// (a file on disk, as used here)
class cRZFileL_0091AC34
{
public:
	cRZFileL_0091AC34(const cIGZString &path);                                       // 0x00918C00
	virtual ~cRZFileL_0091AC34();                                                    // 0x00918C70
	virtual bool Open(uint32_t access, uint32_t create, uint32_t share);    // 0x00919B00
	bool Close();                                                           // 0x009188A5
	uint8_t pad[0x7C];
};
bool RZFileExists_0091AC34(const cIGZString &path);                  // 0x00919E96
bool RZTouchFile_0091AC34(const cIGZString &path, bool truncate);    // 0x00919DC2
bool RZRemoveFile_0091AC34(const cIGZString &path);                  // 0x0091A1A6

// (can a file of that name be opened or created)
#pragma code_seg(".text$0091AC34")
bool RZCanOpenFile_0091AC34(const cIGZString &path)
{
    if (RZFileExists_0091AC34(path))
    {
        cRZFileL_0091AC34 file(path);
        if (file.Open(2, 2, 1))
        {
            file.Close();
            return true;
        }
        return false;
    }
    if (RZTouchFile_0091AC34(path, false))
    {
        RZRemoveFile_0091AC34(path);
        return true;
    }
    else
    {
        return false;
    }
}
#pragma code_seg()
