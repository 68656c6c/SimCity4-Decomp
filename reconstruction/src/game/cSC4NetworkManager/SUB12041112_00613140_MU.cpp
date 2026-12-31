#include <string>
#include <vector>
#include "cRZFile.h"
struct Key_613140_00613140 { Key_613140_00613140(unsigned long t, unsigned long g, unsigned long i) : type(t), group(g), instance(i) {} unsigned long type, group, instance; };
bool GetResourceFile_613140_00613140(const Key_613140_00613140& key, cIGZFile** file, int flags);
class cIniFile_613140_00613140 {
public:
    cIniFile_613140_00613140(cIGZFile* f);
    ~cIniFile_613140_00613140();
    bool EnumEntries(const cRZString& section, bool (*cb)(void*, void*), void* ctx);
    char d[0x3c];
};
struct ElemA_613140_00613140 { int a, b; ElemA_613140_00613140& operator=(const ElemA_613140_00613140& o); };
struct ElemB_613140_00613140 { int a, b, c; ElemB_613140_00613140& operator=(const ElemB_613140_00613140& o); };
struct Table_613140_00613140 { void clear(); char d[0x14]; };
class cRemap_613140_00613140 {
public:
    static bool TexCb_00613140(void*, void*);
    static bool ShadowCb_00613140(void*, void*);
    static bool EdgeCb_00613140(void*, void*);
    static bool UKCb_00613140(void*, void*);
    void Reload();
    char pad_u1[0x30];
    Table_613140_00613140 table;
    std::vector<ElemA_613140_00613140> v44;
    std::vector<ElemA_613140_00613140> v50;
    std::vector<ElemB_613140_00613140> v5c;
};
//@@block 00613140
#pragma code_seg(".text$00613140")
void cRemap_613140_00613140::Reload()
{
    v44.clear();
    v50.clear();
    table.clear();
    v5c.clear();
    cIGZFile* file = 0;
    if (GetResourceFile_613140_00613140(Key_613140_00613140(0, 0x8a5971c5, 0x8a5993b9), &file, 0)) {
        cIniFile_613140_00613140 ini_00613140(file);
        ini_00613140.EnumEntries(cRZString("Texture remapping"), TexCb_00613140, this);
        ini_00613140.EnumEntries(cRZString("Shadow remapping"), ShadowCb_00613140, this);
        ini_00613140.EnumEntries(cRZString("Shadow edge remapping"), EdgeCb_00613140, this);
        ini_00613140.EnumEntries(cRZString("UK path remapping"), UKCb_00613140, this);
    }
    if (file)
        file->Release();
}
#pragma code_seg()
// submitted: wave29-b; model claude-opus-5-5
