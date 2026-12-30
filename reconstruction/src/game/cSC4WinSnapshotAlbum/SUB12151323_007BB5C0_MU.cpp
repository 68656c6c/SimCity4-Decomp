#include <list>
#include <vector>
#include <algorithm>
#include <string>
#include "cRZString.h"
// The game's STLport copies char* ranges (string copy ctor, _M_range_initialize
// at 0x408420) with a __copy byte loop, not memmove: char -> char is not
// treated as OK-to-memcpy there. const char* ranges keep the memmove overload.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
//@@block 007BB5C0

struct cRZDirectory_007BB5C0 {
    cRZDirectory_007BB5C0(const cRZString& path, bool a, bool b, bool c);
    ~cRZDirectory_007BB5C0();
    bool ChangeDirectory(const cRZString& path, bool create);
    void SetFilter(const cRZString& filter, bool b);
    void GetFiles(std::list<cRZString>& out);
    char pad_0x0[0x34];
};
bool DeleteFileRZ_007BB5C0(cRZString* path);
bool RemoveDirectoryTree_007BB5C0(cRZString* path, int recurse);
extern const char* DAT_00b0dbd8_007BB5C0;
extern const char* DAT_00b0dbe0_007BB5C0;
extern const char* DAT_00b0dbe8_007BB5C0;
extern const char* DAT_00b0dbd4_007BB5C0;
class cSC4WinSnapshotAlbum_007BB5C0 {
public:
    char pad_0x0[0x40];
    cRZString mAlbumRoot;
    std::vector<cRZString> mAlbums;

    int update_list_of_album_directories_007BB5C0(bool* changed, bool flag);
    bool DeleteAlbum(unsigned index);
};
#pragma code_seg(".text$007BB5C0")
bool cSC4WinSnapshotAlbum_007BB5C0::DeleteAlbum(unsigned index)
{
    if (index < mAlbums.size()) {
        bool changed;
        cRZString path(mAlbumRoot);
        cRZString dirName;
        std::list<cRZString> files;
        cRZDirectory_007BB5C0 dir(cRZString(), false, false, false);
        path += mAlbums[index];
        dir.ChangeDirectory(path, false);
        files.clear();
        {
            cRZString filter(DAT_00b0dbd8_007BB5C0);
            dir.SetFilter(filter, false);
        }
        dir.GetFiles(files);
        for (std::list<cRZString>::iterator it = files.begin(); it != files.end(); ++it) {
            cRZString& name = *it;
            cRZString file(path);
            file += name;
            DeleteFileRZ_007BB5C0(&file);
        }
        files.clear();
        {
            cRZString filter(DAT_00b0dbe0_007BB5C0);
            dir.SetFilter(filter, false);
        }
        dir.GetFiles(files);
        for (std::list<cRZString>::iterator it2 = files.begin(); it2 != files.end(); ++it2) {
            cRZString& name = *it2;
            cRZString file(path);
            file += name;
            DeleteFileRZ_007BB5C0(&file);
        }
        files.clear();
        {
            cRZString filter(DAT_00b0dbe8_007BB5C0);
            dir.SetFilter(filter, false);
        }
        dir.GetFiles(files);
        for (std::list<cRZString>::iterator it3 = files.begin(); it3 != files.end(); ++it3) {
            cRZString& name = *it3;
            cRZString file(path);
            file += name;
            DeleteFileRZ_007BB5C0(&file);
        }
        dirName = path;
        dirName += DAT_00b0dbd4_007BB5C0;
        DeleteFileRZ_007BB5C0(&dirName);
        files.clear();
        {
            cRZString filter("*.*");
            dir.SetFilter(filter, false);
        }
        dir.GetFiles(files);
        if (files.empty())
            RemoveDirectoryTree_007BB5C0(&path, 1);
        update_list_of_album_directories_007BB5C0(&changed, true);
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
