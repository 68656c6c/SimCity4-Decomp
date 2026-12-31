#include <string>
#include <map>
#include "gzcom.h"
#include "cRZString.h"

bool RZSplitString_0067FE80_0067FE80(const char *text, unsigned int length, char separator, cRZString *fields, unsigned int *count);   // 0x910BD3
extern cRZString DAT_00b47a80_0067FE80;   // the properties ini_0067FE80 path
extern std::map<unsigned int, cRZString> DAT_00b47a94_0067FE80;   // property id -> "name,..."
void PropertyNameCallback_0067FD80_0067FE80(cRZString *key, cRZString *value, void *context);
struct cSCResExemplarFactory_0067FE80_0067FE80 {
    char pad_0x0[0x11];
    bool namesLoaded;   // +0x11
    bool GetPropertyReadableName(unsigned int id, cRZString *out);
};
class cRZIniFile_0067FE80_0067FE80 {
public:
    cRZIniFile_0067FE80_0067FE80(const cRZString &path);   // 0x91CEE3
    ~cRZIniFile_0067FE80_0067FE80();                       // 0x91CDE3
    bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // 0x91D91C
    char pad_0x0[0x3c];
};
#pragma code_seg(".text$0067FE80")
bool cSCResExemplarFactory_0067FE80_0067FE80::GetPropertyReadableName(unsigned int id, cRZString *out)
{
    if (!namesLoaded && !DAT_00b47a80_0067FE80.empty()) {
        cRZIniFile_0067FE80_0067FE80 ini_0067FE80(DAT_00b47a80_0067FE80);
        ini_0067FE80.EnumEntries(cRZString("Properties"), PropertyNameCallback_0067FD80_0067FE80, this);
        namesLoaded = true;
    }
    std::map<unsigned int, cRZString>::iterator it = DAT_00b47a94_0067FE80.find(id);
    if (it != DAT_00b47a94_0067FE80.end()) {
        cRZString fields[6];
        unsigned int count = 6;
        RZSplitString_0067FE80_0067FE80((*it).second.data(), (*it).second.size(), ',', fields, &count);
        if (count >= 5) {
            *out = fields[4];
            return true;
        }
    }
    return false;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
