#include <list>
#include <string>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
//@@block 004DF0A0
struct cRZPathParts_004AA4F0 {
    cRZPathParts_004AA4F0(const cRZString& path);
    ~cRZPathParts_004AA4F0();
    cRZString GetDriveAndDirectory();
    cRZString drive, directory, name, extension, full;
};
extern const char* DAT_00b09574_004AA4F0;
struct SC4NewCityPreferences_004AA4F0 {
    char name[0x200];
    char mayorName[0x200];
    int mode;
};
class cSC4RegionalCity_004AA4F0 {
public:
    void UpdateCityCache(SC4NewCityPreferences_004AA4F0* prefs);
    char pad_0x0[0x38];
    int mode;                  // +0x38
    char pad_0x3c[0xbc - 0x3c];
    cRZString path;            // +0xbc
    cRZString cityName;        // +0xd0
    char pad_0xe4[0xf8 - 0xe4];
    cRZString mayorName;       // +0xf8
};
#pragma code_seg(".text$004AA4F0")
void cSC4RegionalCity_004AA4F0::UpdateCityCache(SC4NewCityPreferences_004AA4F0* prefs)
{
    cityName = prefs->name;
    mayorName = prefs->mayorName;
    mode = prefs->mode;
    cRZPathParts_004AA4F0 parts(path);
    path = parts.GetDriveAndDirectory() + cityName + DAT_00b09574_004AA4F0;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
