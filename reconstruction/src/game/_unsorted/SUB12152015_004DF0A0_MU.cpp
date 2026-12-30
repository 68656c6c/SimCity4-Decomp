#include <list>
#include <string>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
//@@block 004DF0A0
struct cRZDirectory_004DF0A0 {
    cRZDirectory_004DF0A0(const cRZString& path, bool readNow, bool dotDir, bool parentDir);
    ~cRZDirectory_004DF0A0();
    bool ChangeDirectory(const cRZString& path, bool readNow);
    void SetNewDirectoryEntryFilter(const cRZString& filter, bool readNow);
    bool GetFiles(std::list<cRZString>& out);
    static bool DoesAnyEntryExistThatMatchesPattern(const cRZString& pattern);
    char pad_0x0[0x34];
};
bool RZPathDirectory_004DF0A0(const cIGZString& path, cIGZString& dir);
bool RZPathStem_004DF0A0(const cIGZString& path, cIGZString& stem, bool keepExt);
bool FileDelete_004DF0A0(cRZString* path);
extern const char* DAT_00b097e0_004DF0A0;
extern const char* DAT_00b097e4_004DF0A0;
struct G_004DF0A0 { bool FUN_004df0a0(cRZString* base, cRZString* nameOut, cRZString* patternOut); };
#pragma code_seg(".text$004DF0A0")
bool G_004DF0A0::FUN_004df0a0(cRZString* base, cRZString* nameOut, cRZString* patternOut)
{
    *nameOut = cRZString(*base + DAT_00b097e0_004DF0A0);
    *patternOut = cRZString(*base + DAT_00b097e4_004DF0A0);
    if (cRZDirectory_004DF0A0::DoesAnyEntryExistThatMatchesPattern(*patternOut)) {
        std::list<cRZString> files;
        cRZString dirName;
        cRZString stem;
        if (RZPathDirectory_004DF0A0(*patternOut, dirName) && RZPathStem_004DF0A0(*patternOut, stem, true)) {
            cRZDirectory_004DF0A0 dir(cRZString(), false, false, false);
            dir.ChangeDirectory(dirName, false);
            dir.SetNewDirectoryEntryFilter(stem, false);
            if (dir.GetFiles(files) && !files.empty()) {
                cRZString last(files.back());
                *nameOut = dirName + last;
                while (files.size() > 1) {
                    cRZString file(dirName + files.front());
                    FileDelete_004DF0A0(&file);
                    files.pop_front();
                }
            }
        }
    }
    return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
