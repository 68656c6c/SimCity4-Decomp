#include <string>
#include "gzcom.h"
#include "cRZString.h"

typedef void *HKEY_005C2D10_005C2D10;
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA_005C2D10(HKEY_005C2D10_005C2D10 key, const char *subKey, unsigned long options, unsigned long sam, HKEY_005C2D10_005C2D10 *result);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA_005C2D10(HKEY_005C2D10_005C2D10 key, const char *valueName, unsigned long *reserved, unsigned long *type, unsigned char *data, unsigned long *size);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey_005C2D10(HKEY_005C2D10_005C2D10 key);

#pragma code_seg(".text$005C2D10")
cRZString __stdcall ReadRegistryString_005C2D10_005C2D10(HKEY_005C2D10_005C2D10 root, const cIGZString &subKey)
{
    cRZString result("");
    HKEY_005C2D10_005C2D10 key = 0;
    unsigned char *buffer = 0;
    try {
        long err = RegOpenKeyExA_005C2D10(root, subKey.ToChar(), 0, 0x20019, &key);
        if (err == 0) {
            unsigned long size;
            err = RegQueryValueExA_005C2D10(key, 0, 0, 0, 0, &size);
            if (err == 0) {
                buffer = new unsigned char[size];
                if (!buffer)
                    return result;
                unsigned long type;
                err = RegQueryValueExA_005C2D10(key, 0, 0, &type, buffer, &size);
                if (err == 0)
                    result = (const char *)buffer;
                delete[] buffer;
                buffer = 0;
            }
            RegCloseKey_005C2D10(key);
            key = 0;
        }
    } catch (...) {
        if (buffer)
            delete[] buffer;
        if (key) {
            RegCloseKey_005C2D10(key);
            key = 0;
        }
        throw;
    }
    return result;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
