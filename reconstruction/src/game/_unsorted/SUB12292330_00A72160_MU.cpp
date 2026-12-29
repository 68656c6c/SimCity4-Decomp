// Folder names below "Radio" and "Region", built from their parts when the program starts
// (initialisers 00A72160, 00A722A0, 00A723E0; exit destructors 00A7B200, 00A7B220, 00A7B240).
#include <string>
struct __declspec(novtable) IString_00A72160 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class cRZString_00A72160 : public IString_00A72160, public std::string   // cRZString (vtable 0x00A80810) with inline bodies
{
public:
    cRZString_00A72160(const char *text) : std::string(text), refCount(0) {}
    cRZString_00A72160(const std::string &text) : std::string(text), refCount(0) {}
    virtual ~cRZString_00A72160() {}
    unsigned refCount;
};
#pragma code_seg(".text$00A72160")
__declspec(selectany) cRZString_00A72160 gRadioStationsFolder(cRZString_00A72160("Radio") + '\\' + cRZString_00A72160("Stations") + '\\');
#pragma code_seg()
#pragma code_seg(".text$00A722A0")
__declspec(selectany) cRZString_00A72160 gRegionMusicFolder(cRZString_00A72160("Region") + '\\' + cRZString_00A72160("Music") + '\\');
#pragma code_seg()
#pragma code_seg(".text$00A723E0")
__declspec(selectany) cRZString_00A72160 gMayorMusicFolder(cRZString_00A72160("Mayor") + '\\' + cRZString_00A72160("Music") + '\\');
#pragma code_seg()
