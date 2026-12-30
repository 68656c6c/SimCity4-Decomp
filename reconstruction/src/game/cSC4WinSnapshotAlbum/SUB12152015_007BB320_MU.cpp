#include <list>
#include <string>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
//@@block 004DF0A0
#include <vector>
bool RZCreateDirectory_007BB320(const cRZString& path);
bool RZFileCreate_007BB320(const cRZString& path, int flags);
extern const char* DAT_00b0dbf0_007BB320;
extern const char* DAT_00b0dbd4_007BB320;
class cSC4WinSnapshotAlbum_007BB320 {
public:
    char pad_0x0[0x40];
    cRZString mAlbumRoot;
    std::vector<cRZString> mAlbums;

    bool CreateAlbumForCity_007BB320(cRZString* city, unsigned n);
    int update_list_of_album_directories_007BB320(bool* changed, bool flag);
    bool CreateAlbum(cRZString* city, unsigned n);
};
#pragma code_seg(".text$007BB320")
bool cSC4WinSnapshotAlbum_007BB320::CreateAlbum(cRZString* city, unsigned n)
{
    if (CreateAlbumForCity_007BB320(city, n))
        return true;
    cRZString path;
    cRZString dirName;
    cRZString marker;
    dirName.Sprintf(DAT_00b0dbf0_007BB320, city->c_str(), n);
    dirName += '\\';
    path = mAlbumRoot + dirName;
    marker = path;
    marker += DAT_00b0dbd4_007BB320;
    if (RZCreateDirectory_007BB320(path)) {
        RZFileCreate_007BB320(marker, 0);
        bool changed;
        update_list_of_album_directories_007BB320(&changed, false);
        return true;
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
